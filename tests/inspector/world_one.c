/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world_fake.h"

const inspector_source_t *fake_source(const inspector_source_t *keep)
{
    static const inspector_source_t *kept;

    if (keep)
        kept = keep;
    return (kept);
}

static int copy_row(void *ud, const bridge_table_row_t *t,
    bridge_list_ref_t of, bridge_buffer_t out)
{
    const inspector_source_t *s = fake_source(nullptr);
    bridge_column_t c = {};

    for (uint32_t r = 0; r < t->rows; r++) {
        if (t->ids[r] != of.id)
            continue;
        if (s->read_column(ud, t->table, of.type, &c) <= 0
            || (!c.base && out.len))
            return (0);
        if (out.at && c.base)
            memcpy(out.at, (const uint8_t *)c.base + (size_t)r * c.stride,
                out.len < c.stride ? out.len : c.stride);
        return (!c.bits || c.bits[r / 64] >> r % 64 & 1 ? 1
            : BRIDGE_READ_OFF);
    }
    return (-2);
}

static int copy_cell(void *ud, uint64_t id, uint32_t type,
    bridge_buffer_t out)
{
    bridge_cell_t cells[4] = {};
    const fake_type_t *t = fake_find(nullptr, type, 0);
    int count = fake_read_cells(ud, type, cells, 4);

    for (int i = 0; i < count; i++) {
        if (cells[i].id != id)
            continue;
        if (out.at)
            memcpy(out.at, cells[i].value, out.len < t->size ? out.len
                : t->size);
        return (1);
    }
    return (count < 0 ? -1 : 0);
}

int fake_read_value(void *ud, uint64_t id, uint32_t type,
    bridge_buffer_t out)
{
    const inspector_source_t *s = fake_source(nullptr);
    const fake_type_t *t = fake_find(nullptr, type, 0);
    bridge_table_row_t tables[2] = {};
    int count = s->list_tables(ud, tables, 2);
    int got = -2;

    if (*(int *)ud == FAKE_READ_VALUE_FOUR)
        return (4);
    if (*(int *)ud == FAKE_READ_VALUE || !t || count < 0
        || t->storage == BRIDGE_MESSAGE || out.len < t->size)
        return (-1);
    if (id != 0 && id != 12 && (id < 5 || id > 9 || id == 6))
        return (BRIDGE_READ_DEAD);
    for (int i = 0; got == -2 && i < count; i++)
        got = copy_row(ud, &tables[i], (bridge_list_ref_t){ id, type, 0 },
            out);
    if (t->storage == BRIDGE_SPARSE_SET || t->storage == BRIDGE_SINGLETON)
        return (copy_cell(ud, id, type, out));
    return (got == -2 ? 0 : got);
}
