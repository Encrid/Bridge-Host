/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

void world_add_row(world_t *w, uint32_t type, uint64_t id, const void *cell)
{
    const bridge_declared_t *d = w->types[type].described[0].at;
    world_row_t *row = &w->rows[type][w->counts[type]++];

    row->id = id;
    row->on = id != 5 || type != 0;
    memcpy(row->cell, cell, d ? d->size : 0);
}

static void fill_names(world_t *w)
{
    bridge_text_t names[2] = { { 0, 3 }, { 0, 0 } };
    uint8_t cell[WORLD_CELL] = {};

    memcpy(w->arena, "ada", 3);
    w->arena_used = 3;
    memcpy(cell, &names[1], sizeof(names[1]));
    memcpy(cell + 8, &(uint64_t){ 0x0102'5A03'0000'0001 }, 8);
    world_add_row(w, 2, 12, cell);
    memcpy(cell, &names[0], sizeof(names[0]));
    memcpy(cell + 8, &(int32_t){ 2 }, 4);
    world_add_row(w, 2, 9, cell);
}

static void fill_bags(world_t *w)
{
    const uint16_t steps[] = { 3, 4, 5 };
    const float spot[] = { 1, 2, 3 };
    bridge_items_t heads[3] = { { 8, 3 }, { 16, 1 }, { 28, 3 } };
    uint8_t cell[WORLD_CELL] = {};

    memcpy(w->arena + 8, steps, sizeof(steps));
    memcpy(w->arena + 16, spot, sizeof(spot));
    memcpy(w->arena + 28, "bag", 3);
    w->arena_used = 32;
    memcpy(cell, &heads[0], sizeof(heads[0]));
    memcpy(cell + 12, &heads[1], sizeof(heads[1]));
    memcpy(cell + 32, &heads[2], sizeof(heads[2]));
    world_add_row(w, 5, 9, cell);
    memset(cell, 0, sizeof(cell));
    world_add_row(w, 5, 12, cell);
}

void world_fill(world_t *w)
{
    float bodies[2][8] = { { 1.5f, 2.5f, 3.5f }, { 0.25f, -1, 8 } };
    uint32_t inv[4] = { 1, 2, 3, 4 };
    uint64_t tick = 42;
    uint8_t cell[WORLD_CELL] = {};

    memcpy(&bodies[0][3], &(int32_t){ 100 }, 4);
    memcpy(&bodies[1][3], &(int32_t){ 7 }, 4);
    memcpy(&bodies[0][4], &(uint64_t){ 5 }, 8);
    memcpy(&bodies[1][4], &(uint64_t){ 77 }, 8);
    memcpy(&bodies[0][6], &(uint64_t){ 78 }, 8);
    memcpy(&bodies[1][6], &(uint64_t){ 9 }, 8);
    world_add_row(w, 0, 9, bodies[0]);
    world_add_row(w, 0, 5, bodies[1]);
    world_add_row(w, 1, 12, cell);
    world_add_row(w, 1, 5, cell);
    fill_names(w);
    world_add_row(w, 3, 12, inv);
    world_add_row(w, 4, 0, &tick);
    if (w->type_count > 5)
        fill_bags(w);
}

void world_change(world_t *w, enum setup_change change)
{
    const uint8_t cell[WORLD_CELL] = {};

    if (change == CHANGE_TAG || change == CHANGE_INV)
        world_add_row(w, change == CHANGE_TAG ? 1 : 3, 9, cell);
    if (change == CHANGE_SWAP) {
        w->rows[0][0].id = 5;
        w->rows[0][1].id = 9;
    }
}
