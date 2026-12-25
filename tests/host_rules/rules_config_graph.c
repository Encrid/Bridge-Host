/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules_config.h"

static void link(rules_graph_t *g, uint32_t from, uint32_t into)
{
    if (g->links == RULES_LINKS || from >= into || into >= g->files)
        return;
    g->from[g->links] = from;
    g->into[g->links++] = into;
}

static void link_file(uint64_t *s, bool ladder, rules_graph_t *g, uint32_t at)
{
    const uint32_t above = (at - 1) / 2 * 2;

    if (ladder)
        link(g, above - (at > 2), at);
    else
        link(g, rules_next(s) % at, at);
    if (ladder && at > 2)
        link(g, above, at);
    if (!ladder && rules_next(s) % 2)
        link(g, rules_next(s) % at, at);
}

static void draw_values(uint64_t *s, uint32_t index, rules_graph_t *g)
{
    const uint32_t rare = index < 4 ? 1'000 : 2 + rules_next(s) % 3;

    for (uint32_t i = 0; i < g->files; i++)
        if (!(rules_next(s) % rare) || i + 1 == g->files)
            g->value[i] = 1 + rules_next(s) % 3 / 2;
    g->local = index == 1 ? 2 : rules_next(s) % 3;
}

void rules_draw_graph(uint64_t *s, uint32_t index, rules_graph_t *g)
{
    const bool ladder = index % 3 ? index > 3 && rules_next(s) % 2 : index < 4;
    const uint32_t last = index == 3 ? 100 : 40;

    *g = (rules_graph_t){ .files = index == 1 || index == 2
        ? RULES_FILES + index - 1 : 1 + rules_next(s) % last };
    g->files = ladder ? 1 + last : g->files;
    for (uint32_t i = 1; i < g->files; i++)
        link_file(s, ladder, g, i);
    draw_values(s, index, g);
}

void rules_find_graph(rules_graph_t *g, bool flat)
{
    bool seen[RULES_FILES + 1] = { true };

    if (g->local == 2)
        return;
    for (uint32_t l = 0; l < g->links; l++)
        if (seen[g->from[l]] && (flat || !g->value[g->from[l]]))
            seen[g->into[l]] = true;
    for (uint32_t i = 0; i < g->files; i++)
        g->first[i] = seen[i] && g->value[i];
}
