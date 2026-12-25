/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"

static uint32_t count_types(void *ud)
{
    return (((const limit_t *)ud)->row_types);
}

static uint32_t count_rows(void *ud, uint32_t type)
{
    limit_t *l = ud;

    l->row_calls++;
    if (l->rows[type] > LIMIT_SMALL && l->row_calls > l->row_types)
        return (0);
    return (l->rows[type]);
}

static save_row_t get_row(void *ud, uint32_t, uint32_t row)
{
    return ((save_row_t){ row + 1, ((const limit_t *)ud)->value, true, {} });
}

static uint32_t get_list(void *ud, bridge_list_ref_t ref, const void **items)
{
    limit_t *l = ud;

    if (l->seen_count < LIMIT_SEEN)
        l->seen[l->seen_count] = ref.field;
    l->seen_count++;
    *items = l->items;
    return (l->item_count);
}

save_source_t limit_get_source(void)
{
    return ((save_source_t){ count_types, limit_get_type, count_rows,
        get_row, get_list, limit_get(), nullptr, 0, 0 });
}
