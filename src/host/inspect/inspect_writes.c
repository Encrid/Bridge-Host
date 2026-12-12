/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

int inspect_write(void *ud, const char *identity, const bridge_edit_t *edits,
    uint32_t count)
{
    return (bridge_write(ud, identity, edits, count));
}

int inspect_spawn(void *ud, const char *identity, uint64_t *ids,
    uint32_t count)
{
    return (bridge_spawn(ud, identity, ids, count));
}

int inspect_list_systems(void *ud, bridge_system_row_t *out, int max)
{
    return (bridge_list_systems(ud, out, max));
}

int inspect_system_terms(void *ud, uint32_t system, bridge_system_term_t *out,
    int max)
{
    return (bridge_system_terms(ud, system, out, max));
}

int inspect_system_after(void *ud, uint32_t system, uint32_t *out, int max)
{
    return (bridge_system_after(ud, system, out, max));
}
