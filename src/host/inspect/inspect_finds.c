/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "inspect.h"

int inspect_match(void *ud, const bridge_match_t *query, uint64_t *out,
    int max)
{
    return (bridge_match(ud, query, out, max));
}

int inspect_read_value(void *ud, uint64_t id, uint32_t type,
    bridge_buffer_t out)
{
    return (bridge_read_value(ud, id, type, out));
}
