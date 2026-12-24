/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

void edges_change(edge_file_t *e)
{
    e->bytes[0] = edges_pick(4) ? 'm' : 'x';
    e->bytes[1] = e->name[0];
    e->bytes[2] = (char)('a' + (e->bytes[2] + 1 - 'a') % 26);
    e->dirty = true;
}

int look_path(content_t *, enum deploy_look, seeing_t *s)
{
    edges_t *g = edges_get();
    edge_file_t *e = g->files;

    if (g->fails == s->at)
        return (-1);
    for (uint32_t i = 0; i < s->c->dp->d.files; i++, e++) {
        if (e->at != s->at || !e->dirty)
            continue;
        see_file(s, e->name, nullptr, e->name);
        if (!e->loads && !edges_pick(4)) {
            edges_change(e);
            see_file(s, e->name, nullptr, e->name);
        }
        e->dirty = false;
    }
    return (0);
}
