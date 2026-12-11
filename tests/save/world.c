/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "world.h"

static void add_row(world_t *w, uint32_t type, uint64_t id, const void *cell)
{
    const bridge_declaration_t *d = w->types[type].described[0].at;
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
    add_row(w, 2, 12, cell);
    memcpy(cell, &names[0], sizeof(names[0]));
    memcpy(cell + 8, &(int32_t){ 2 }, 4);
    add_row(w, 2, 9, cell);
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
    add_row(w, 0, 9, bodies[0]);
    add_row(w, 0, 5, bodies[1]);
    add_row(w, 1, 12, cell);
    add_row(w, 1, 5, cell);
    fill_names(w);
    add_row(w, 3, 12, inv);
    add_row(w, 4, 0, &tick);
}

static void print_row(const world_t *w, const save_type_t *t,
    const world_row_t *row)
{
    const bridge_declaration_t *d = t->described[0].at;
    save_source_t s = world_get_source((world_t *)w);

    printf("%s %llu:", show_name(t), (unsigned long long)row->id);
    show_value(t, row->cell, s.get_text, s.ud);
    printf("%s\n", d->storage == BRIDGE_TOGGLE && !row->on ? " off" : "");
}

void world_print(const world_t *w)
{
    for (uint32_t i = 0; i < w->type_count; i++)
        for (uint32_t r = 0; r < w->counts[i]; r++)
            print_row(w, &w->types[i], &w->rows[i][r]);
}
