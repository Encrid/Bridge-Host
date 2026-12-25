/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules_rpc.h"

static void request_id(gen_t *g)
{
    static const char *const ids[] = { "{}", "[]", "true", "false", "[1]",
        "{\"a\":1}" };

    put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%s,\"method\":"
        "\"world.modules\"}", ids[pick(g, 6)]);
    want_error(g, "null", INSPECTOR_INVALID_REQUEST,
        "id is a string, a number or null");
}

static void request_form(gen_t *g, uint32_t kind, uint32_t n)
{
    static const char *const scalars[] = { "5", "\"x\"", "true", "false",
        "null", "-1.5e3" };

    want_error(g, "null", INSPECTOR_INVALID_REQUEST, kind == 0
        ? "a batch is not served: send one request at a time"
        : "a request is a JSON object");
    if (kind == 1) {
        put(&g->req, "%s", scalars[pick(g, 6)]);
        return;
    }
    put(&g->req, "[");
    for (uint32_t i = 0; i < n; i++)
        put(&g->req, "%s{\"jsonrpc\":\"2.0\",\"id\":%u,\"method\":"
            "\"world.modules\"}", i ? "," : "", i);
    put(&g->req, "]");
}

static void request_head(gen_t *g, uint32_t kind, uint32_t n, bool fault)
{
    static const char *const versions[] = { "\"1.0\"", "\"2\"", "2.0",
        "\"2.00\"", "null", "\"\"" };
    static const char *const methods[] = { "7", "null", "true", "[]", "{}",
        "-0.5" };

    if (kind == 3 && fault)
        put(&g->req, "{\"jsonrpc\":%s,\"id\":%u,\"method\":"
            "\"world.modules\"}", versions[pick(g, 6)], n);
    if (kind == 3 && !fault)
        put(&g->req, "{\"id\":%u,\"method\":\"world.modules\"}", n);
    g->reach[REACH_METHOD_KIND] += kind == 4 && fault;
    if (kind == 4 && fault)
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%u,\"method\":%s}", n,
            methods[pick(g, 6)]);
    if (kind == 4 && !fault)
        put(&g->req, "{\"jsonrpc\":\"2.0\",\"id\":%u}", n);
    g->want.len = 0;
    put(&g->want, "{\"jsonrpc\":\"2.0\",\"id\":%u,\"error\":{\"code\":"
        "-32600,\"message\":\"%s\"}}", n, kind == 3
        ? "jsonrpc is \\\"2.0\\\"" : "method is a string");
}

static bool request_bytes(gen_t *g)
{
    uint32_t bytes = 64 + pick(g, 256);
    char why[96];

    put_request(g, &g->req, "1", true);
    while (g->req.len <= bytes)
        put(&g->req, " ");
    snprintf(why, sizeof(why), "the bytes of the request are %zu, past the %u "
        "of [inspector] bytes", g->req.len, bytes);
    want_error(g, "null", INSPECTOR_LIMIT, why);
    if (is(g, "valid"))
        bytes = (uint32_t)g->req.len;
    return (ask(g, 4096, bytes));
}

bool rule_request(gen_t *g)
{
    uint32_t kind = pick(g, 6);
    uint32_t n = pick(g, 4);

    mark(g, kind);
    if (kind == 0 && n == 0)
        mark(g, REACH_EMPTY_BATCH);
    g->req.len = 0;
    if (kind == 5)
        return (request_bytes(g));
    if (kind == 2)
        request_id(g);
    if (kind <= 1)
        request_form(g, kind, n);
    if (kind >= 3)
        request_head(g, kind, n, pick(g, 4));
    if (is(g, "valid"))
        put_request(g, &g->req, "1", false);
    return (ask(g, 4096, 65'536));
}
