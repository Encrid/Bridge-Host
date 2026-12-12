/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge.h"

int bridge_save_systems(void *ud, bridge_system_row_t *out, int max)
{
    return (bridge_list_systems(ud, out, max));
}

int bridge_save_terms(void *ud, uint32_t system, bridge_system_term_t *out,
    int max)
{
    return (bridge_system_terms(ud, system, out, max));
}

int bridge_save_after(void *ud, uint32_t system, uint32_t *out, int max)
{
    return (bridge_system_after(ud, system, out, max));
}
