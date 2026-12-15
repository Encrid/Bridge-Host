/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

void put_u64(uint8_t *at, uint64_t value)
{
    memcpy(at, &value, sizeof(value));
}

uint64_t get_u64(const uint8_t *at)
{
    uint64_t value = 0;

    memcpy(&value, at, sizeof(value));
    return (value);
}

void put_u16(uint8_t *at, uint16_t value)
{
    memcpy(at, &value, sizeof(value));
}

uint16_t get_u16(const uint8_t *at)
{
    uint16_t value = 0;

    memcpy(&value, at, sizeof(value));
    return (value);
}

uint32_t ring_newer(const shape_t *s, uint8_t *ring, uint64_t step)
{
    uint32_t newer = 0;

    for (uint32_t i = 0; i < s->baselines; i++)
        newer += get_u64(shape_kept(s, ring, i)) > step;
    return (newer);
}
