/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_config.h"

static bool is_whole(const entry_t *e, const rules_nest_t *n)
{
    const value_t *v = &e->value;
    uint32_t lists = 0;

    for (; v->kind == MANIFEST_LIST && v->count; lists++)
        v = &v->items[v->count - 1];
    return (v->kind == MANIFEST_WHOLE && e->depth == 1 + n->tables
        && lists == n->levels - n->tables);
}

static void count_nest(const rules_try_t *t, const rules_nest_t *n)
{
    t->reach[LEVELS_MOST] += n->levels == RULES_LEVELS;
    t->reach[LEVELS_OVER] += n->levels > RULES_LEVELS;
    t->reach[LEVELS_LISTS] += n->levels - n->tables > 1;
    t->reach[LEVELS_TABLES] += n->tables > 1;
    t->reach[LEVELS_LINE] += n->line > 3;
}

static void check_nest(rules_try_t *t, const config_t *c, bool read,
    const rules_nest_t *n)
{
    char want[128];

    snprintf(want, sizeof(want), "_rules_levels.toml:%u: a value with more "
        "than 32 levels\n", n->line);
    if (read != (n->levels <= RULES_LEVELS - t->mutant))
        snprintf(t->fault, RULES_FAULT, "a value of %u levels is %s",
            n->levels, read ? "taken" : "refused");
    else if (!read && !strstr(rules_heard()->text, want))
        snprintf(t->fault, RULES_FAULT, "no line: %.200s", want);
    else if (read && !is_whole(&c->files[0].toml.entries[3], n))
        snprintf(t->fault, RULES_FAULT, "a value lost some of its levels");
}

bool rules_levels(rules_try_t *t)
{
    static rules_nest_t n;
    char path[RULES_PATH];
    uint64_t s = t->seed * RULES_SPREAD | 1;
    config_t c = {};

    rules_make_nest(&s, t->index, &n);
    count_nest(t, &n);
    rules_make_path(path, RULES_PATH, "rules_levels.toml");
    if (!rules_put_file(path, n.text))
        return (strcpy(t->fault, "cannot write the file"), false);
    rules_hear_clear();
    check_nest(t, &c, config_read(&c, path), &n);
    config_free(&c);
    return (!t->fault[0]);
}
