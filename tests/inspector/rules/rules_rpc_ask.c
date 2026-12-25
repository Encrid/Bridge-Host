/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_rpc.h"

static const char *const MODULES = "{\"modules\":[{\"identity\":\"game\","
    "\"state\":\"running\",\"split\":3},{\"identity\":\"physics\","
    "\"state\":\"stopped\",\"split\":1}],\"count\":3,\"next\":2}";

void want_error(gen_t *g, const char *id, int32_t code, const char *message)
{
    g->want.len = 0;
    put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"error\":{\"code\":%d,"
        "\"message\":\"%s\"}}", id, code, message);
}

void want_result(gen_t *g, const char *id)
{
    g->want.len = 0;
    put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"result\":%s}", id,
        MODULES);
}

static int list_modules([[maybe_unused]] void *ud, bridge_module_info_t *out,
    int max)
{
    const bridge_module_info_t rows[] = {
        { "game", BRIDGE_RUNNING, 3, {} },
        { "physics", BRIDGE_STOPPED, 1, {} },
        { "ui", BRIDGE_RUNNING, 1, {} }
    };
    int n = max < 3 ? max : 3;

    memcpy(out, rows, (size_t)n * sizeof(rows[0]));
    return (n);
}

static void put_fault(gen_t *g, const char *out, size_t n)
{
    int req = g->req.len > RULES_SHOW ? RULES_SHOW : (int)g->req.len;
    int got = n > RULES_SHOW ? RULES_SHOW : (int)n;
    int want = g->want.len > RULES_SHOW ? RULES_SHOW : (int)g->want.len;

    snprintf(g->fault, sizeof(g->fault), "request %.*s: answer %.*s, "
        "not %.*s", req, g->req.text, got, out ? out : "", want,
        g->want.text);
    for (char *c = g->fault; *c; c++)
        if ((unsigned char)*c < ' ')
            *c = ' ';
}

bool ask(gen_t *g, uint32_t tokens, uint32_t bytes)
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
        put_fault(g, out, n);
    inspector_close(in);
    return (same);
}
