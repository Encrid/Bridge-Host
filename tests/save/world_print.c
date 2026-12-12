/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "world.h"

static void print_row(const world_t *w, const save_type_t *t,
    const world_row_t *row)
{
    const bridge_declaration_t *d = t->described[0].at;
    save_source_t s = world_get_source((world_t *)w);

    printf("%s %llu:", show_name(t), (unsigned long long)row->id);
    show_value(t, row->cell, world_get_list, s.ud);
    printf("%s\n", d->storage == BRIDGE_TOGGLE && !row->on ? " off" : "");
}

void world_print(const world_t *w)
{
    for (uint32_t i = 0; i < w->type_count; i++)
        for (uint32_t r = 0; r < w->counts[i]; r++)
            print_row(w, &w->types[i], &w->rows[i][r]);
}
