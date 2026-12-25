/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

int inspector_serve(inspector_server_t *)
{
    return (0);
}

bool host_inspect_open(host_t *)
{
    return (true);
}

void host_inspect_close(host_t *)
{
}

void content_unload_all(content_t *)
{
}

void say_end(const host_t *)
{
    edges_t *g = edges_get();

    snprintf(g->entered, sizeof(g->entered), "%s", g->text);
}
