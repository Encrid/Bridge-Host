/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rb.h"

static int find_type(void *ud, const char *name, net_found_t *out)
{
    uint64_t room[256];
    bridge_description_t d = {};
    const int count = bridge_count_types(ud);
    int64_t len = 0;

    for (int i = 0; i < count; i++) {
        len = bridge_describe(ud, nullptr, (uint32_t)i,
            (bridge_buffer_t){ room, sizeof(room) });
        if (len <= 0 || (uint64_t)len > sizeof(room))
            continue;
        memcpy(&d, room, sizeof(d));
        if (d.declaration.name_len == strlen(name) && !memcmp((uint8_t *)room
            + d.declaration.name, name, d.declaration.name_len)) {
            *out = (net_found_t){ (uint32_t)i, d.declaration.size,
                d.declaration.storage == BRIDGE_TABLE, {} };
            return (1);
        }
    }
    return (count < 0 ? -1 : 0);
}

static int64_t read_changes(void *ud, uint32_t since, net_changed_t *out,
    uint32_t max)
{
    return (bridge_read_changes(ud, since, (bridge_changed_t *)out,
        (int)max));
}

static int64_t list_tables(void *ud, net_table_t *out, uint32_t max)
{
    return (bridge_list_tables(ud, (bridge_table_row_t *)out, (int)max));
}

static int read_column(void *ud, uint32_t table, uint32_t type,
    net_column_t *out)
{
    return (bridge_read_column(ud, table, type, (bridge_column_t *)out));
}

net_world_t rb_calls(bridge_world_t *w)
{
    return ((net_world_t){ .read_tick = rb_read_tick,
        .take_image = rb_take_image, .take_delta = rb_take_delta,
        .checksum = rb_checksum, .apply = rb_apply, .find_type = find_type,
        .read_changes = read_changes, .list_tables = list_tables,
        .read_column = read_column, .spawn_at = rb_spawn_at,
        .write = rb_write, .run = rb_run, .ud = w });
}
