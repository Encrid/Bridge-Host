/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

static int list_modules(void *ud, bridge_module_info_t *out, int max)
{
    return (bridge_list_modules(ud, out, max));
}

static int profile(void *ud, bridge_profile_row_t *out, int max)
{
    return (bridge_profile(ud, out, max));
}

static int usage(void *ud, bridge_budget_t *used, bridge_budget_t *most)
{
    return (bridge_usage(ud, used, most));
}

static int module_usage(void *ud, bridge_module_usage_row_t *out, int max)
{
    return (bridge_module_usage(ud, out, max));
}

inspector_source_t inspect_get_source(bridge_world_t *w)
{
    return ((inspector_source_t){ list_modules, profile, usage, module_usage,
        inspect_count_types, inspect_describe, inspect_list_tables,
        inspect_table_types, inspect_read_column, inspect_read_cells,
        inspect_read_list, inspect_read_messages, inspect_write, inspect_spawn,
        inspect_list_systems, inspect_system_terms, inspect_system_after,
        inspect_match, inspect_read_value, inspect_set_system,
        inspect_system_on, inspect_read_tick, inspect_read_changes, w });
}
