/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_config.h"

static void put(rules_texts_t *x, const char *text)
{
    strcpy(x->said + x->said_len, text);
    x->said_len += strlen(text);
}

static void put_list(rules_texts_t *x)
{
    put(x, "[");
    for (uint32_t i = 0; i < x->count; i++)
        put(x, "7, ");
    put(x, "]");
}

static void put_table(uint64_t *s, rules_texts_t *x)
{
    const bool nests = rules_next(s) % 2;
    char member[32];

    put(x, "{");
    for (uint64_t i = nests ? rules_next(s) % RULES_KEYS : 0; i > 0; i--)
        put(x, "a.");
    put(x, nests ? "a = {" : "");
    for (uint32_t i = 0; i < x->count; i++) {
        snprintf(member, sizeof(member), "%sk%u = 1", i ? ", " : "", i);
        put(x, member);
    }
    put(x, nests ? "}}" : "}");
}

void rules_draw_default(uint64_t *s, bool first, rules_texts_t *x)
{
    x->count = 1 + (uint32_t)(rules_next(s) % RULES_KEYS);
    x->ends = first || rules_next(s) % 2;
    if (!x->ends && rules_next(s) % 2)
        x->count %= 2;
    x->said_len = 0;
    if (x->ends)
        put_list(x);
    else
        put_table(s, x);
}
