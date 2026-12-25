/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

bool edges_holds(const edge_file_t *e, uint32_t at)
{
    return (!e->gone && (e->at == at || e->also == at));
}

void edges_mark(edge_file_t *e)
{
    for (uint32_t i = 0; i < EDGE_PATHS; i++)
        e->dirty[i] = e->at == i || e->also == i;
}

void edges_change(edge_file_t *e)
{
    e->bytes[0] = edges_pick(4) ? 'm' : 'x';
    e->bytes[1] = e->name[0];
    e->bytes[2] = (char)('a' + (e->bytes[2] + 1 - 'a') % 26);
    edges_mark(e);
}

const char *edges_check_file(const edge_file_t *e, bool read)
{
    const edges_t *g = edges_get();

    if (e->loads > 1 || g->dropped)
        return ("a module whose file stays is unloaded or loads again");
    if (read && e->gone && e->loads)
        return ("a module whose file is gone stays loaded");
    if (read && !e->gone && (e->bytes[0] == 'm' && !e->loaded) != g->mutant)
        return ("a module that a look met is never loaded");
    return (nullptr);
}
