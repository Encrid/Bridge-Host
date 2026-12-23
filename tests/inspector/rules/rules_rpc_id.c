/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules_rpc.h"

static bool id_none(gen_t *g)
{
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

void mark(gen_t *g, uint32_t item)
{
    g->reach[item]++;
}

bool rule_id(gen_t *g)
{
    text_t id = {};
    uint32_t kind = pick(g, 4);

    mark(g, kind);
    if (kind == 3)
        return (id_none(g));
    if (kind == 0)
        put_number(g, &id);
    if (kind == 1)
        put_string(g, &id);
    if (kind == 2)
        put(&id, "null");
    put_request(g, &g->req, id.text, true);
    if (is(g, "other"))
        put(&id, "0");
    want_result(g, id.text);
    return (ask(g, 4096, 65'536));
}
