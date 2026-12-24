/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

void content_free(content_t *)
{
}

int os_path_entry(const char *)
{
    return (3);
}

os_watch_t *os_watch_start(const char *folder, uint32_t)
{
    edges_t *g = edges_get();
    os_watch_t *w = &g->watches[folder[0] - '0'];

    *w = (os_watch_t){ (uint32_t)(folder[0] - '0'), edges_pick(8), {} };
    for (uint32_t i = 0; i < EDGE_FILES; i++)
        if (g->files[i].at == w->at)
            g->files[i].dirty = false;
    return (w->on ? w : nullptr);
}

int os_watch_take(os_watch_t *w, const char **name)
{
    edges_t *g = edges_get();

    if (!edges_pick(16))
        return (-1);
    for (uint32_t i = 0; i < g->h.dp.d.files; i++) {
        if (g->files[i].at != w->at || !g->files[i].dirty)
            continue;
        g->files[i].dirty = false;
        *name = g->files[i].name;
        return (1);
    }
    return (0);
}

void os_watch_stop(os_watch_t *w)
{
    if (w)
        w->on = false;
}
