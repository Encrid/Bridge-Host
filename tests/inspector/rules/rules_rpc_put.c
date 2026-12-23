/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>

#include "rules_rpc.h"

uint64_t next(gen_t *g)
{
    g->state ^= g->state << 13;
    g->state ^= g->state >> 7;
    g->state ^= g->state << 17;
    return (g->state);
}

uint32_t pick(gen_t *g, uint32_t n)
{
    return ((uint32_t)(next(g) % n));
}

void put(text_t *t, const char *format, ...)
{
    va_list args;
    int n;

    va_start(args, format);
    n = vsnprintf(t->text + t->len, RULES_TEXT - t->len, format, args);
    va_end(args);
    if (n > 0 && t->len + (size_t)n < RULES_TEXT)
        t->len += (size_t)n;
}

void put_space(gen_t *g, text_t *t)
{
    static const char *const spaces[] = { "", "", " ", "\t", "\n", "\r",
        "  " };

    put(t, "%s", spaces[pick(g, 7)]);
}

void put_string(gen_t *g, text_t *t)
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
