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
    world_row_t *row = &w->rows[type][w->counts[type]++];

    row->id = id;
    memcpy(row->cell, cell, w->types[type]->size);
}

void world_fill(world_t *w)
{
    float bodies[2][4] = { { 1.5f, 2.5f, 3.5f, 0 }, { 0.25f, -1, 8, 0 } };
    world_text_t names[2] = { { "ada", 3, 0 }, { "", 0, 0 } };
    uint32_t inv[4] = { 1, 2, 3, 4 };
    uint64_t tick = 42;
    uint8_t cell[WORLD_CELL] = {};

    memcpy(&bodies[0][3], &(int32_t){ 100 }, 4);
    memcpy(&bodies[1][3], &(int32_t){ 7 }, 4);
    add_row(w, 0, 9, bodies[0]);
    add_row(w, 0, 5, bodies[1]);
    add_row(w, 1, 12, cell);
    add_row(w, 1, 5, cell);
    memcpy(cell, &names[1], sizeof(names[1]));
    memcpy(cell + 16, &(int32_t){ 1 }, 4);
    add_row(w, 2, 12, cell);
    memcpy(cell, &names[0], sizeof(names[0]));
    memcpy(cell + 16, &(int32_t){ 2 }, 4);
    add_row(w, 2, 9, cell);
    add_row(w, 3, 12, inv);
    add_row(w, 4, 0, &tick);
}

static void print_field(const save_field_t *f, const uint8_t *cell)
{
    const world_text_t *text = (const world_text_t *)cell;
    const char *join = "";
    float real;

    memcpy(&real, cell, sizeof(real));
    printf(" %s=", f->path);
    if (f->kind == BRIDGE_FIELD_TEXT)
        printf("'%.*s'", (int)text->len, text->text);
    else if (f->kind == BRIDGE_FIELD_FLOAT)
        printf("%g", real);
    else if (f->kind == BRIDGE_FIELD_UINT64)
        printf("%llu", *(const unsigned long long *)cell);
    for (uint32_t i = 0; f->kind < BRIDGE_FIELD_INT64 && i < f->count; i++) {
        printf("%s%d", join, ((const int32_t *)cell)[i]);
        join = ",";
    }
    if (f->kind == BRIDGE_FIELD_ENUM)
        printf("%d", *(const int32_t *)cell);
}

static void print_row(const save_type_t *t, const world_row_t *row)
{
    printf("%s %llu:", t->name, (unsigned long long)row->id);
    for (uint32_t f = 0; f < t->field_count; f++)
        print_field(&t->fields[f], row->cell + t->fields[f].offset);
    printf("\n");
}

void world_print(const world_t *w)
{
    for (uint32_t i = 0; i < w->type_count; i++)
        for (uint32_t r = 0; r < w->counts[i]; r++)
            print_row(w->types[i], &w->rows[i][r]);
}
