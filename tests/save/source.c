/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static uint32_t count_types(void *ud)
{
    return (((world_t *)ud)->type_count);
}

static uint32_t count_rows(void *ud, uint32_t type)
{
    return (((world_t *)ud)->counts[type]);
}

static save_row_t get_row(void *ud, uint32_t type, uint32_t row)
{
    world_row_t *r = &((world_t *)ud)->rows[type][row];

    return ((save_row_t){ r->id, r->cell, r->on, {} });
}

save_source_t world_get_source(world_t *w)
{
    return ((save_source_t){ count_types, world_get_type, count_rows, get_row,
        world_source_list, w, nullptr, 0, 0 });
}
