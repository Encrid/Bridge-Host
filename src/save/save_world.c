/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "save.h"

static uint32_t count_types(void *ud)
{
    return (((save_world_t *)ud)->type_count);
}

const save_type_t *save_world_get_type(void *ud, uint32_t type)
{
    return (&((save_world_t *)ud)->types[type]);
}

static uint32_t count_rows(void *ud, uint32_t type)
{
    return (((save_world_t *)ud)->counts[type]);
}

static save_row_t get_row(void *ud, uint32_t type, uint32_t row)
{
    save_world_t *w = ud;

    return (w->rows[w->first[type] + row]);
}

save_source_t save_world_source(save_world_t *w)
{
    return ((save_source_t){ count_types, save_world_get_type, count_rows,
        get_row, save_world_get_text, w, nullptr, 0, 0 });
}
