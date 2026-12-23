/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules_rpc.h"

void put_number(gen_t *g, text_t *t)
{
    static const char *const fractions[] = { "", ".5", ".25", ".0" };
    static const char *const exponents[] = { "", "e5", "E-3", "e+2" };
    const char *sign = pick(g, 2) ? "-" : "";
    uint32_t whole = 0;

    if (!pick(g, 2))
        whole = pick(g, 9999) + 1;
    put(t, "%s%u", sign, whole);
    put(t, "%s", fractions[pick(g, 4)]);
    put(t, "%s", exponents[pick(g, 4)]);
}

static void put_members(gen_t *g, text_t *t, uint32_t kind, int depth)
{
    uint32_t n = pick(g, 4);

    put(t, "%c", kind == 3 ? '[' : '{');
    for (uint32_t i = 0; i < n; i++) {
        put_space(g, t);
        if (i)
            put(t, ",");
        if (kind == 4)
            put(t, "\"k%u\":", pick(g, 99));
        put_space(g, t);
        put_value(g, t, depth + 1);
    }
    put(t, "%c", kind == 3 ? ']' : '}');
}

void put_value(gen_t *g, text_t *t, int depth)
{
    static const char *const words[] = { "true", "false", "null" };
    uint32_t kind = pick(g, depth > 3 ? 3 : 5);

    if (kind == 0)
        put_number(g, t);
    if (kind == 1)
        put_string(g, t);
    if (kind == 2)
        put(t, "%s", words[pick(g, 3)]);
    if (kind >= 3)
        put_members(g, t, kind, depth);
}

void put_request(gen_t *g, text_t *t, const char *id, bool params)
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
