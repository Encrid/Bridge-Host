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

int bridge_save_text(void *ud, uint32_t at, uint32_t len, const char **bytes)
{
    return (bridge_read_text(ud, at, len, bytes));
}

int bridge_save_usage(void *ud, bridge_budget_t *used, bridge_budget_t *most)
{
    return (bridge_usage(ud, used, most));
}
