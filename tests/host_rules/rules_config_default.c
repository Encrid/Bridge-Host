/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "deploy.h"
#include "rules_config.h"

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

    rules_draw_default(&s, !t->index, &x);
    *rules_asked() = 0;
    why = state_parse(nullptr, x.said, &v) ? nullptr : "no memory";
    x.ends ^= t->mutant;
    why = why ? why : check_default(&x, &v);
    t->reach[x.ends ? DEFAULT_LIST : DEFAULT_TABLE]++;
    t->reach[DEFAULT_LONG] += x.said_len > 1'500;
    t->reach[DEFAULT_ONE] += !x.ends && x.count == 1;
    t->reach[DEFAULT_EMPTY] += !strcmp(x.said, "{}");
    manifest_free_value(&v);
    return (snprintf(t->fault, RULES_FAULT, "%s", why ? why : ""), !why);
}
