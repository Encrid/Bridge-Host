/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

uint32_t world_get_list(void *ud, const uint8_t *value, uint32_t at,
    const void **items)
{
    bridge_items_t h = {};

    memcpy(&h, value + at, sizeof(h));
    *items = ((world_t *)ud)->arena + h.at;
    return (h.count);
}

uint32_t world_source_list(void *ud, bridge_list_ref_t ref,
    const void **items)
{
    const world_t *w = ud;
    uint32_t r = 0;

    while (r < w->counts[ref.type] && w->rows[ref.type][r].id != ref.id)
        r++;
    if (r == w->counts[ref.type])
        return (0);
    return (world_get_list(ud, w->rows[ref.type][r].cell, ref.field, items));
}
