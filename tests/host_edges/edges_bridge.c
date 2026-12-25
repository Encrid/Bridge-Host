/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

int host_load(void *, const bridge_artifact_t *)
{
    return (0);
}

int host_reload(void *, const bridge_artifact_t *, uint32_t)
{
    return (0);
}

int host_unload(void *, const char *identity)
{
    edges_t *g = edges_get();
    edge_file_t *e = &g->files[identity[0] - '0'];

    g->dropped = g->dropped || !e->gone;
    g->works++;
    e->loads = 0;
    e->loaded = false;
    return (0);
}

bool host_ask(void *, const char *, const char *, const char *)
{
    return (true);
}
