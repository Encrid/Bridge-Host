/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#undef calloc
#undef malloc
#include "rooms.h"

rooms_t *rooms_get(void)
{
    static rooms_t rooms;

    return (&rooms);
}

uint64_t rooms_next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x >> 11);
}

void *rooms_calloc(size_t count, size_t size)
{
    const uint64_t bytes = (uint64_t)count * size;

    rooms_get()->asked += bytes;
    return (__builtin_calloc(1, bytes < ROOMS_REAL ? bytes : ROOMS_REAL));
}

void *rooms_malloc(size_t bytes)
{
    return (rooms_calloc(1, bytes));
}
