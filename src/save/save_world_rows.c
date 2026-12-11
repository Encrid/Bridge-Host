/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static bool put_row(save_world_t *w, uint32_t type, save_row_t row)
{
    if (w->first[type] + w->counts[type] == w->first[type + 1])
        return (save_world_fail(w, "the source changed while it was read"));
    w->rows[w->first[type] + w->counts[type]++] = row;
    return (true);
}

static bool put_column(save_world_t *w, const bridge_table_row_t *t,
    uint32_t type)
{
    bridge_column_t c = {};
    const uint8_t *base = nullptr;
    bool good = true;

    if (type >= w->type_count)
        return (save_world_fail(w, "the source gave a type past the count"));
    if (!w->rows) {
        w->counts[type] += t->rows;
        return (true);
    }
    if (w->r.read_column(w->r.ud, t->table, type, &c) != 1)
        return (save_world_fail(w, "the source refused a column"));
    base = c.base;
    for (uint32_t r = 0; good && r < t->rows; r++)
        good = put_row(w, type, (save_row_t){ t->ids[r], base ? base
            + (size_t)r * c.stride : nullptr, !c.bits
            || (c.bits[r / 64] >> r % 64 & 1), {} });
    return (good);
}

static bool walk_table(save_world_t *w, const bridge_table_row_t *t)
{
    int count = w->r.table_types(w->r.ud, t->table, nullptr, 0);
    uint32_t *types = count >= 0 ? calloc((size_t)count + 1, 4) : nullptr;
    bool good = types
        && w->r.table_types(w->r.ud, t->table, types, count) == count;

    if (!good)
        save_world_fail(w, types || count < 0
            ? "the source refused the types of a table" : "no memory");
    for (int i = 0; good && i < count; i++)
        good = put_column(w, t, types[i]);
    free(types);
    return (good);
}

static bool walk_cells(save_world_t *w, uint32_t type)
{
    int count = w->r.read_cells(w->r.ud, type, nullptr, 0);
    bridge_cell_t *cells = nullptr;
    bool good = false;

    if (count >= 0 && !w->rows) {
        w->counts[type] += (uint32_t)count;
        return (true);
    }
    cells = count >= 0 ? calloc((size_t)count + 1, sizeof(*cells)) : nullptr;
    good = cells && w->r.read_cells(w->r.ud, type, cells, count) == count;
    if (!good)
        save_world_fail(w, cells || count < 0
            ? "the source refused the cells of a type" : "no memory");
    for (int i = 0; good && i < count; i++)
        good = put_row(w, type, (save_row_t){ cells[i].id, cells[i].value,
            true, {} });
    free(cells);
    return (good);
}

bool save_walk_world(save_world_t *w)
{
    const bridge_declaration_t *d = nullptr;
    bool good = true;

    for (uint32_t i = 0; good && i < w->table_count; i++)
        good = walk_table(w, &w->tables[i]);
    for (uint32_t i = 0; good && i < w->type_count; i++) {
        d = w->described[i].at;
        if (d->kind == BRIDGE_ENUM || d->kind == BRIDGE_BITMASK)
            continue;
        if (d->storage != BRIDGE_TABLE && d->storage != BRIDGE_TOGGLE)
            good = walk_cells(w, i);
    }
    return (good);
}
