/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bridge_host_inspector.h"
#include "rows.h"

constexpr int RULES_TRIES = 64;
constexpr size_t RULES_TEXT = 16'384;
constexpr uint32_t RULES_PAGE = 2;

static const char *seeds_path;

static const char *const PARSE_TEXT = "the request is not JSON, or it has "
    "more tokens than the inspector holds";

static const char *const MODULES = "{\"modules\":[{\"identity\":\"game\","
    "\"state\":\"running\",\"split\":3},{\"identity\":\"physics\","
    "\"state\":\"stopped\",\"split\":1}],\"count\":3,\"next\":2}";

typedef struct {
    char text[RULES_TEXT];
    size_t len;
} text_t;

typedef struct {
    uint64_t state;
    const char *mutant;
    char fault[512];
    text_t req;
    text_t want;
} gen_t;

static uint64_t next(gen_t *g)
{
    g->state ^= g->state << 13;
    g->state ^= g->state >> 7;
    g->state ^= g->state << 17;
    return (g->state);
}

static uint32_t pick(gen_t *g, uint32_t n)
{
    return ((uint32_t)(next(g) % n));
}

static void put(text_t *t, const char *format, ...)
{
    va_list args;
    int n;

    va_start(args, format);
    n = vsnprintf(t->text + t->len, RULES_TEXT - t->len, format, args);
    va_end(args);
    if (n > 0 && t->len + (size_t)n < RULES_TEXT)
        t->len += (size_t)n;
}

static void put_space(gen_t *g, text_t *t)
{
    static const char *const spaces[] = { "", "", " ", "\t", "\n", "\r",
        "  " };

    put(t, "%s", spaces[pick(g, 7)]);
}

static void put_string(gen_t *g, text_t *t)
{
    static const char *const parts[] = { "a", "Z", "09", "\\\"", "\\\\",
        "\\/", "\\b", "\\f", "\\n", "\\r", "\\t", "\\u00e9", "\\u12AF",
        " ", "~" };
    uint32_t n = pick(g, 6);

    put(t, "\"");
    for (uint32_t i = 0; i < n; i++)
        put(t, "%s", parts[pick(g, 15)]);
    put(t, "\"");
}

static void put_number(gen_t *g, text_t *t)
{
    static const char *const fractions[] = { "", ".5", ".25", ".0" };
    static const char *const exponents[] = { "", "e5", "E-3", "e+2" };

    put(t, "%s%u%s%s", pick(g, 2) ? "-" : "", pick(g, 2) ? 0 : pick(g, 9999)
        + 1, fractions[pick(g, 4)], exponents[pick(g, 4)]);
}

static void put_value(gen_t *g, text_t *t, int depth)
{
    static const char *const words[] = { "true", "false", "null" };
    uint32_t kind = pick(g, depth > 3 ? 3 : 5);
    uint32_t n = pick(g, 4);

    if (kind == 0)
        put_number(g, t);
    if (kind == 1)
        put_string(g, t);
    if (kind == 2)
        put(t, "%s", words[pick(g, 3)]);
    if (kind == 3 || kind == 4)
        put(t, "%c", kind == 3 ? '[' : '{');
    for (uint32_t i = 0; kind >= 3 && i < n; i++) {
        put_space(g, t);
        if (i)
            put(t, ",");
        if (kind == 4)
            put(t, "\"k%u\":", pick(g, 99));
        put_space(g, t);
        put_value(g, t, depth + 1);
    }
    if (kind == 3 || kind == 4)
        put(t, "%c", kind == 3 ? ']' : '}');
}

static void put_request(gen_t *g, text_t *t, const char *id, bool params)
{
    t->len = 0;
    put(t, "{");
    put_space(g, t);
    put(t, "\"jsonrpc\":\"2.0\"");
    if (id)
        put(t, ",\"id\":%s", id);
    put(t, ",");
    put_space(g, t);
    put(t, "\"method\":\"world.modules\"");
    if (params) {
        put(t, ",\"params\":{\"k\":");
        put_value(g, t, 0);
        put(t, "}");
    }
    put_space(g, t);
    put(t, "}");
}

static void want_error(gen_t *g, const char *id, int32_t code,
    const char *message)
{
    g->want.len = 0;
    put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"error\":{\"code\":%d,"
        "\"message\":\"%s\"}}", id, code, message);
}

static void want_result(gen_t *g, const char *id)
{
    g->want.len = 0;
    put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"result\":%s}", id,
        MODULES);
}

static int list_modules(void *ud, bridge_module_info_t *out, int max)
{
    const bridge_module_info_t rows[] = {
        { "game", BRIDGE_RUNNING, 3, {} },
        { "physics", BRIDGE_STOPPED, 1, {} },
        { "ui", BRIDGE_RUNNING, 1, {} }
    };
    int n = max < 3 ? max : 3;

    (void)ud;
    memcpy(out, rows, (size_t)n * sizeof(rows[0]));
    return (n);
}

static bool ask(gen_t *g, uint32_t tokens, uint32_t bytes)
{
    inspector_source_t source = { .list_modules = list_modules };
    inspector_config_t c = { &source, tokens, 8, RULES_PAGE, bytes, 0, 0,
        nullptr };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);
    const char *out = nullptr;
    size_t n = 0;
    bool same = false;

    if (!in) {
        snprintf(g->fault, sizeof(g->fault), "open: %s", why);
        return (false);
    }
    n = inspector_answer(in, g->req.text, g->req.len, &out);
    same = n == g->want.len && !memcmp(out, g->want.text, n);
    if (!same)
        snprintf(g->fault, sizeof(g->fault), "request %.*s: answer %.*s, "
            "not %.*s", (int)(g->req.len > 160 ? 160 : g->req.len),
            g->req.text, (int)(n > 160 ? 160 : n), out ? out : "",
            (int)(g->want.len > 160 ? 160 : g->want.len), g->want.text);
    for (char *c = g->fault; *c; c++)
        if ((unsigned char)*c < ' ')
            *c = ' ';
    inspector_close(in);
    return (same);
}

static bool is(const gen_t *g, const char *mutant)
{
    return (g->mutant && !strcmp(g->mutant, mutant));
}

/* Each generated valid request is read; each cut of it, a byte after it,
** more than 32 levels and more tokens than the inspector holds give -32700. */
static bool rule_parse(gen_t *g)
{
    static const char junk[] = "x,]}1\"{:";
    text_t whole;
    uint32_t n = pick(g, 12);
    uint32_t tokens = 16 + pick(g, 16);
    uint32_t depth = 1 + pick(g, 40);

    put_request(g, &g->req, "1", true);
    whole = g->req;
    want_result(g, "1");
    if (!ask(g, 4096, 65'536))
        return (false);
    g->req.len = 1 + pick(g, (uint32_t)whole.len - 1);
    if (is(g, "nocut"))
        g->req.len = whole.len;
    want_error(g, "null", INSPECTOR_PARSE_ERROR, PARSE_TEXT);
    if (!ask(g, 4096, 65'536))
        return (false);
    g->req = whole;
    put(&g->req, "%s%c", pick(g, 2) ? " " : "", junk[pick(g, 8)]);
    if (!ask(g, 4096, 65'536))
        return (false);
    g->req.len = 0;
    for (uint32_t i = 0; i < depth; i++)
        put(&g->req, "[");
    for (uint32_t i = 0; i < depth; i++)
        put(&g->req, "]");
    if (depth <= 32)
        want_error(g, "null", INSPECTOR_INVALID_REQUEST,
            "a batch is not served: send one request at a time");
    if (!ask(g, 4096, 65'536))
        return (false);
    g->req.len = 0;
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"world.modules\","
        "\"params\":{\"a\":[");
    for (uint32_t i = 0; i < n; i++)
        put(&g->req, "%s%u", i ? "," : "", i);
    put(&g->req, "]}}");
    if (11 + n <= tokens)
        want_result(g, "1");
    else
        want_error(g, "null", INSPECTOR_PARSE_ERROR, PARSE_TEXT);
    return (ask(g, tokens, 65'536));
}

/* Each request with one fault of form gets -32600 with the text of that
** fault, and the id when the id was read. */
static bool rule_request(gen_t *g)
{
    static const char *const scalars[] = { "5", "\"x\"", "true", "false",
        "null", "-1.5e3" };
    static const char *const ids[] = { "{}", "[]", "true", "false", "[1]",
        "{\"a\":1}" };
    static const char *const versions[] = { "\"1.0\"", "\"2\"", "2.0",
        "\"2.00\"", "null", "\"\"" };
    static const char *const methods[] = { "7", "null", "true", "[]", "{}",
        "-0.5" };
    uint32_t kind = pick(g, 6);
    uint32_t n = pick(g, 4);
    uint32_t bytes = 64 + pick(g, 256);

    g->req.len = 0;
    if (kind == 0) {
        put(&g->req, "[");
        for (uint32_t i = 0; i < n; i++)
            put(&g->req, "%s{\"jsonrpc\":\"2.0\",\"id\":%u,\"method\":"
                "\"world.modules\"}", i ? "," : "", i);
        put(&g->req, "]");
        want_error(g, "null", INSPECTOR_INVALID_REQUEST,
            "a batch is not served: send one request at a time");
    }
    if (kind == 1) {
        put(&g->req, "%s", scalars[pick(g, 6)]);
        want_error(g, "null", INSPECTOR_INVALID_REQUEST,
            "a request is a JSON object");
    }
    if (kind == 2) {
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":"
            "\"world.modules\"}", ids[pick(g, 6)]);
        want_error(g, "null", INSPECTOR_INVALID_REQUEST,
            "id is a string, a number or null");
    }
    if (kind == 3) {
        if (pick(g, 4))
            put(&g->req, "{\"jsonrpc\":%s,\"id\":%u,\"method\":"
                "\"world.modules\"}", versions[pick(g, 6)], n);
        else
            put(&g->req, "{\"id\":%u,\"method\":\"world.modules\"}", n);
        g->want.len = 0;
        put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%u,\"error\":{\"code\":"
            "-32600,\"message\":\"jsonrpc is \\\"2.0\\\"\"}}", n);
    }
    if (kind == 4) {
        if (pick(g, 4))
            put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%u,\"method\":%s}", n,
                methods[pick(g, 6)]);
        else
            put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%u}", n);
        g->want.len = 0;
        put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%u,\"error\":{\"code\":"
            "-32600,\"message\":\"method is a string\"}}", n);
    }
    if (kind == 5) {
        put_request(g, &g->req, "1", true);
        while (g->req.len <= bytes)
            put(&g->req, " ");
        want_error(g, "null", INSPECTOR_INVALID_REQUEST,
            "the request is larger than the bytes of the inspector");
        if (is(g, "valid"))
            bytes = (uint32_t)g->req.len;
        return (ask(g, 4096, bytes));
    }
    if (is(g, "valid"))
        put_request(g, &g->req, "1", false);
    return (ask(g, 4096, 65'536));
}

/* Each method name that is not known, or a known name written with an
** escape, gets -32601 and the id. */
static bool rule_method(gen_t *g)
{
    static const char *const prefixes[] = { "world.", "", "rpc.", "World." };
    uint32_t n = 1 + pick(g, 10);
    char id[32];

    snprintf(id, sizeof(id), "%u", pick(g, 100'000));
    g->req.len = 0;
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":\"%s", id,
        prefixes[pick(g, 4)]);
    if (pick(g, 4)) {
        for (uint32_t i = 0; i < n; i++)
            put(&g->req, "%c", 'a' + pick(g, 26));
        put(&g->req, "_%u", pick(g, 1000));
    } else {
        g->req.len = 0;
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":\"world."
            "modul\\u00%x5", id, 6);
    }
    if (is(g, "known")) {
        g->req.len = 0;
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":\"world."
            "modules", id);
    }
    put(&g->req, "\"}");
    want_error(g, id, INSPECTOR_NO_METHOD, "method not found");
    return (ask(g, 4096, 65'536));
}

/* Params that are not an object, a from that is not a whole number of
** 32 bits, or a most outside 1 to the page get -32602; good ones are read. */
static bool rule_params(gen_t *g)
{
    static const char *const others[] = { "[]", "[1]", "5", "\"x\"", "true",
        "null" };
    static const char *const froms[] = { "-1", "1.5", "4294967296", "\"0\"",
        "true", "1e2", "-0.5", "99999999999" };
    static const char *const mosts[] = { "0", "-1", "\"1\"", "1.5", "null",
        "[]" };
    uint32_t kind = pick(g, 3);
    char value[32];
    bool good = is(g, "good");

    g->req.len = 0;
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"%s\",\"params\":",
        pick(g, 2) ? "world.modules" : "world.nothing");
    if (kind == 0) {
        put(&g->req, "%s}", good ? "{}" : others[pick(g, 6)]);
        want_error(g, "1", INSPECTOR_INVALID_PARAMS, "params is an object");
    }
    if (kind == 1) {
        g->req.len = 0;
        snprintf(value, sizeof(value), "%u", (uint32_t)next(g));
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":"
            "\"world.modules\",\"params\":{\"from\":%s}}", good ? value
            : froms[pick(g, 8)]);
        want_error(g, "1", INSPECTOR_INVALID_PARAMS,
            "from is a whole number");
    }
    if (kind == 2) {
        g->req.len = 0;
        snprintf(value, sizeof(value), "%u", RULES_PAGE + 1 + pick(g,
            100'000));
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":"
            "\"world.modules\",\"params\":{\"most\":%s}}", good ? "1"
            : pick(g, 2) ? value : mosts[pick(g, 6)]);
        want_error(g, "1", INSPECTOR_INVALID_PARAMS,
            "most is a whole number, from 1 to the page of the inspector");
    }
    return (ask(g, 4096, 65'536));
}

/* The id comes back with its exact text; a request with no id gets no
** answer, valid or not. */
static bool rule_id(gen_t *g)
{
    text_t id = {};
    uint32_t kind = pick(g, 4);

    if (kind == 0)
        put_number(g, &id);
    if (kind == 1)
        put_string(g, &id);
    if (kind == 2)
        put(&id, "null");
    if (kind == 3) {
        put_request(g, &g->req, nullptr, pick(g, 2));
        if (pick(g, 2)) {
            g->req.len = 0;
            put(&g->req, "%s", pick(g, 2) ? "{}" : "{\"jsonrpc\":\"1.0\"}");
        }
        g->want.len = 0;
        if (is(g, "other"))
            put(&g->want, "x");
        return (ask(g, 4096, 65'536));
    }
    put_request(g, &g->req, id.text, true);
    if (is(g, "other"))
        put(&id, "0");
    want_result(g, id.text);
    return (ask(g, 4096, 65'536));
}

typedef struct {
    const char *name;
    bool (*check)(gen_t *g);
} rule_t;

static const rule_t RULES[] = {
    { "parse", rule_parse },
    { "request", rule_request },
    { "method", rule_method },
    { "params", rule_params },
    { "id", rule_id }
};

static int run(int count, char **words)
{
    const rule_t *rule = nullptr;
    FILE *f = fopen(seeds_path, "r");
    unsigned long long seed = 0;
    int seeds = 0;

    for (size_t i = 0; count >= 2 && i < sizeof(RULES) / sizeof(RULES[0]);
        i++)
        if (!strcmp(words[1], RULES[i].name))
            rule = &RULES[i];
    if (!rule || !f) {
        printf("no rule or no seeds\n");
        if (f)
            fclose(f);
        return (2);
    }
    while (fscanf(f, "%llu", &seed) == 1) {
        static gen_t g;

        g = (gen_t){ .state = seed * 2'685'821'657'736'338'717ULL | 1,
            .mutant = count >= 3 ? words[2] : nullptr };
        for (int i = 0; i < RULES_TRIES; i++)
            if (!rule->check(&g)) {
                printf("seed %llu: %s\n", seed, g.fault);
                fclose(f);
                return (1);
            }
        seeds++;
    }
    fclose(f);
    printf("rule %s: %d seeds pass\n", rule->name, seeds);
    return (0);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (printf("usage: inspector-rules <seeds>\n"), 2);
    seeds_path = argv[1];
    return (rows_run(run));
}
