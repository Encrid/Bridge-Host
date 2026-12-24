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

int walk_path(content_t *c, uint32_t at, see_fn *see, void *ud)
{
    const edges_t *g = edges_get();
    const bool fails = g->fails == at;

    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (g->files[i].at == at && !(fails && edges_pick(2)))
            see(ud, g->files[i].name, nullptr, g->files[i].name);
    return (fails ? -1 : 1);
}

bool walk_name(const char *path, see_fn *see, void *ud)
{
    edges_t *g = edges_get();
    edge_file_t *e = &g->files[path[0] - '0'];

    if (g->fails == e->at)
        return (false);
    see(ud, path, nullptr, path);
    if (!e->loads && !edges_pick(4)) {
        edges_change(e);
        see(ud, path, nullptr, path);
    }
    return (true);
}

char *join_path(const char *, const char *name)
{
    char *path = malloc(8);

    if (path)
        memcpy(path, name, 8);
    return (path);
}

bool is_ignored(content_t *, const char *)
{
    return (false);
}
