/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

int inspect_read_cells(void *ud, uint32_t type, bridge_cell_t *out, int max)
{
    return (bridge_read_cells(ud, type, out, max));
}

int64_t inspect_read_list(void *ud, bridge_list_ref_t ref,
    const void **items, uint32_t *room)
{
    return (bridge_read_list(ud, ref, items, room));
}

int inspect_read_messages(void *ud, uint32_t type, void *out, uint32_t len)
{
    return (bridge_read_messages(ud, type, out, len));
}
