/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge.h"

static int count_types(void *ud)
{
    return (bridge_count_types(ud));
}

static int64_t describe(void *ud, const char *name, uint32_t index,
    bridge_buffer_t out)
{
    return (bridge_describe(ud, name, index, out));
}

static int list_tables(void *ud, bridge_table_row_t *out, int max)
{
    return (bridge_list_tables(ud, out, max));
}

static int table_types(void *ud, uint32_t table, uint32_t *out, int max)
{
    return (bridge_table_types(ud, table, out, max));
}

save_reads_t bridge_save_reads(bridge_world_t *w)
{
    return ((save_reads_t){ count_types, describe, list_tables, table_types,
        bridge_save_column, bridge_save_cells, bridge_save_text, w });
}
