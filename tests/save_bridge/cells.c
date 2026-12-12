/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge.h"

int bridge_save_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out)
{
    return (bridge_read_column(ud, table, type, out));
}

int bridge_save_cells(void *ud, uint32_t type, bridge_cell_t *out, int max)
{
    return (bridge_read_cells(ud, type, out, max));
}

int64_t bridge_save_list(void *ud, bridge_list_ref_t ref, const void **items,
    uint32_t *room)
{
    return (bridge_read_list(ud, ref, items, room));
}

