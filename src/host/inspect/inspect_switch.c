/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

int inspect_set_system(void *ud, uint32_t system, bool on)
{
    return (bridge_set_system(ud, system, on));
}

int inspect_system_on(void *ud, uint32_t system)
{
    return (bridge_system_on(ud, system));
}
