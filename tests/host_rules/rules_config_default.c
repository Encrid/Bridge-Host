/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "deploy.h"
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
    char member[32];

    put(x, "{");
    for (uint64_t i = rules_next(s) % RULES_KEYS; i > 0; i--)
        put(x, "a.");
    put(x, "a = {");
    for (uint32_t i = 0; i <= x->count; i++) {
        snprintf(member, sizeof(member), "%sk%u = 1", i ? ", " : "", i);
        put(x, member);
    }
    put(x, "}}");
}

static const char *check_default(const rules_texts_t *x, const value_t *v)
{
    if (*rules_asked() > 16 * x->said_len + RULES_PATH)
        return ("a default takes more memory than 16 times its text");
    if (x->ends)
        return (v->kind == MANIFEST_LIST && v->count == x->count
            ? nullptr : "a list is not read as its items");
    return (v->kind == MANIFEST_TEXT && !strcmp(v->text, x->said)
        ? nullptr : "a table is not read as its text");
}

bool rules_default(rules_try_t *t)
{
    static rules_texts_t x;
    uint64_t s = t->seed * RULES_SPREAD | 1;
    value_t v = {};
    const char *why = nullptr;

    x.count = 1 + (uint32_t)(rules_next(&s) % RULES_KEYS);
    x.ends = t->index ? rules_next(&s) % 2 : true;
    x.said_len = 0;
    if (x.ends)
        put_list(&x);
    else
        put_table(&s, &x);
    *rules_asked() = 0;
    why = state_parse(nullptr, x.said, &v) ? nullptr : "no memory";
    x.ends ^= t->mutant;
    why = why ? why : check_default(&x, &v);
    t->reach[x.ends ? DEFAULT_LIST : DEFAULT_TABLE]++;
    t->reach[DEFAULT_LONG] += x.said_len > 1'500;
    manifest_free_value(&v);
    return (snprintf(t->fault, RULES_FAULT, "%s", why ? why : ""), !why);
}
