/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules_rpc.h"

static void method_name(gen_t *g, const char *id)
{
    static const char *const prefixes[] = { "world.", "", "rpc.", "World." };
    uint32_t n = 1 + pick(g, 10);
    bool plain = pick(g, 4);

    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":\"%s", id,
        prefixes[pick(g, 4)]);
    mark(g, plain ? 0 : 1);
    if (plain) {
        for (uint32_t i = 0; i < n; i++)
            put(&g->req, "%c", 'a' + pick(g, 26));
        put(&g->req, "_%u", pick(g, 1000));
        return;
    }
    g->req.len = 0;
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":\"world."
        "modul\\u00%x5", id, 6);
}

bool rule_method(gen_t *g)
{
    char id[32];

    snprintf(id, sizeof(id), "%u", pick(g, 100'000));
    g->req.len = 0;
    method_name(g, id);
    if (is(g, "known")) {
        g->req.len = 0;
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":\"world."
            "modules", id);
    }
    put(&g->req, "\"}");
    want_error(g, id, INSPECTOR_NO_METHOD, "method not found");
    return (ask(g, 4096, 65'536));
}

static void params_from(gen_t *g, bool good)
{
    static const char *const froms[] = { "-1", "1.5", "4294967296", "\"0\"",
        "true", "1e2", "-0.5", "99999999999" };
    char value[32];

    snprintf(value, sizeof(value), "%u", (uint32_t)next(g));
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":"
        "\"world.modules\",\"params\":{\"from\":%s}}", good ? value
        : froms[pick(g, 8)]);
    want_error(g, "1", INSPECTOR_INVALID_PARAMS, "from is a whole number");
}

static void params_most(gen_t *g, bool good)
{
    static const char *const mosts[] = { "0", "-1", "\"1\"", "1.5", "null",
        "[]" };
    char value[32];
    const char *most = mosts[pick(g, 6)];

    snprintf(value, sizeof(value), "%u", RULES_PAGE + 1 + pick(g, 100'000));
    if (pick(g, 2))
        most = value;
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":"
        "\"world.modules\",\"params\":{\"most\":%s}}", good ? "1" : most);
    want_error(g, "1", INSPECTOR_INVALID_PARAMS,
        "most is a whole number, from 1 to the page of the inspector");
}

bool rule_params(gen_t *g)
{
    static const char *const others[] = { "[]", "[1]", "5", "\"x\"", "true",
        "null" };
    uint32_t kind = pick(g, 3);
    bool good = is(g, "good");

    mark(g, kind);
    g->req.len = 0;
    if (kind == 1)
        params_from(g, good);
    if (kind == 2)
        params_most(g, good);
    if (kind != 0)
        return (ask(g, 4096, 65'536));
    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"%s\",\"params\":",
        pick(g, 2) ? "world.modules" : "world.nothing");
    put(&g->req, "%s}", good ? "{}" : others[pick(g, 6)]);
    want_error(g, "1", INSPECTOR_INVALID_PARAMS, "params is an object");
    return (ask(g, 4096, 65'536));
}
