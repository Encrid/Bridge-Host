/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "lockstep.h"

void wire_put_u16(uint8_t *at, uint16_t value)
{
    at[0] = (uint8_t)value;
    at[1] = (uint8_t)(value >> 8);
}

void wire_put_u32(uint8_t *at, uint32_t value)
{
    wire_put_u16(at, (uint16_t)value);
    wire_put_u16(at + 2, (uint16_t)(value >> 16));
}

void wire_put_u64(uint8_t *at, uint64_t value)
{
    wire_put_u32(at, (uint32_t)value);
    wire_put_u32(at + 4, (uint32_t)(value >> 32));
}

uint32_t wire_get(const uint8_t *at, uint32_t bytes)
{
    uint32_t value = 0;

    for (uint32_t i = bytes; i > 0; i--)
        value = value << 8 | at[i - 1];
    return (value);
}

uint64_t wire_get_u64(const uint8_t *at)
{
    return ((uint64_t)wire_get(at + 4, 4) << 32 | wire_get(at, 4));
}
