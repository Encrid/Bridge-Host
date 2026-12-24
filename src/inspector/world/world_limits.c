/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <string.h>

#include "world.h"

void world_clear(uint8_t *out, uint32_t count, uint32_t size)
{
    memset(out, 0, (size_t)count * size);
}

bool world_is_whole(uint32_t size)
{
    return (size - 1 <= 7);
}
