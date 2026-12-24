/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules_config.h"

static void find_and_count(rules_try_t *t, rules_graph_t *g)
{
    bool has[3] = {};

    rules_find_graph(g, t->mutant);
    rules_hear_clear();
    for (uint32_t i = 0; i < g->files; i++)
        has[g->first[i] ? g->value[i] : 0] = true;
    t->reach[PRESETS_MOST] += g->files == RULES_FILES;
    t->reach[PRESETS_OVER] += g->files > RULES_FILES;
    t->reach[PRESETS_CLASH] += has[1] && has[2];
    t->reach[PRESETS_LOCAL] += g->local == 2;
    t->reach[PRESETS_SHARED] += g->links >= g->files;
}

bool rules_presets(rules_try_t *t)
{
    static rules_graph_t g;
    char path[RULES_PATH];
    uint64_t s = t->seed * RULES_SPREAD | 1;
    config_t c = {};
    const char *why = nullptr;

    rules_draw_graph(&s, t->index, &g);
    find_and_count(t, &g);
    if (!rules_write_graph(&g, path))
        why = "the files are not written";
    else if (config_read(&c, path) != (g.files <= RULES_FILES))
        why = "a deployment of 256 files is refused, or one of 257 is read";
    else
        why = g.files > RULES_FILES ? rules_check_over(&g)
            : rules_check_find(&g, &c);
    config_free(&c);
    if (why)
        snprintf(t->fault, RULES_FAULT, "%s: %u files", why, g.files);
    return (!why);
}
