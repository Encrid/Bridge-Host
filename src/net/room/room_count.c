/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "room.h"

size_t net_times(uint32_t a, uint32_t b)
{
    return ((size_t)a * b);
}

bool net_fits(uint32_t a, uint32_t b)
{
    return ((uint64_t)a * b <= UINT32_MAX);
}

uint32_t net_plus(uint32_t a, uint32_t b)
{
    return (a > UINT32_MAX - b ? UINT32_MAX : a + b);
}
