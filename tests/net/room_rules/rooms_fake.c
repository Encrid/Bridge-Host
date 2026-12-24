/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <string.h>

#include "rooms.h"

static void never(void)
{
    abort();
}

static int find_type(void *, const char *name, net_found_t *out)
{
    *out = (net_found_t){ 0, (uint32_t)strlen(name), true, {} };
    return (1);
}

net_transport_t rooms_transport(void)
{
    net_transport_t t = {};

    t.send = (typeof(t.send))never;
    t.receive = (typeof(t.receive))never;
    return (t);
}

net_world_t rooms_world(void)
{
    net_world_t w = { .find_type = find_type };

    w.read_tick = (typeof(w.read_tick))never;
    w.read_changes = (typeof(w.read_changes))never;
    w.list_tables = (typeof(w.list_tables))never;
    w.read_column = (typeof(w.read_column))never;
    w.spawn_at = (typeof(w.spawn_at))never;
    w.write = (typeof(w.write))never;
    return (w);
}
