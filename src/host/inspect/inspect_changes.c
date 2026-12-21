/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

int64_t inspect_read_tick(void *ud)
{
    return (bridge_read_tick(ud));
}

int inspect_read_changes(void *ud, uint32_t since, bridge_changed_t *out,
    int max)
{
    return (bridge_read_changes(ud, since, out, max));
}
