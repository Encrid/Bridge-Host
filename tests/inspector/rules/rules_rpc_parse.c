/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_rpc.h"

static const char *const PARSE_TEXT = "the request is not JSON, or it has "
    "more tokens than the inspector holds";

static bool parse_cut(gen_t *g)
{
    static const char junk[] = "x,]}1\"{:";
    text_t whole;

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
    return (ask(g, 4096, 65'536));
}

static bool parse_depth(gen_t *g)
{
    uint32_t depth = 1 + pick(g, 40);

    g->req.len = 0;
    for (uint32_t i = 0; i < depth; i++)
        put(&g->req, "[");
    for (uint32_t i = 0; i < depth; i++)
        put(&g->req, "]");
    want_error(g, "null", INSPECTOR_PARSE_ERROR, PARSE_TEXT);
    if (depth <= 32)
        want_error(g, "null", INSPECTOR_INVALID_REQUEST,
            "a batch is not served: send one request at a time");
    return (ask(g, 4096, 65'536));
}

static bool parse_tokens(gen_t *g)
{
    uint32_t n = pick(g, 12);
    uint32_t tokens = 16 + pick(g, 16);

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

bool is(const gen_t *g, const char *mutant)
{
    return (g->mutant && !strcmp(g->mutant, mutant));
}

bool rule_parse(gen_t *g)
{
    return (parse_cut(g) && parse_depth(g) && parse_tokens(g));
}
