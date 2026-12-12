/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

int inspect_count_types(void *ud)
{
    return (bridge_count_types(ud));
}

int64_t inspect_describe(void *ud, const char *name, uint32_t index,
    bridge_buffer_t out)
{
    return (bridge_describe(ud, name, index, out));
}

int inspect_list_tables(void *ud, bridge_table_row_t *out, int max)
{
    return (bridge_list_tables(ud, out, max));
}

int inspect_table_types(void *ud, uint32_t table, uint32_t *out, int max)
{
    return (bridge_table_types(ud, table, out, max));
}

int inspect_read_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out)
{
    return (bridge_read_column(ud, table, type, out));
}
