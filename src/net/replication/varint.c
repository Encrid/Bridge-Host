/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replication.h"

#if defined(BH_TEST_CUT_TENTH) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_TENTH is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_TENTH
constexpr bool CUT_TENTH = true;
#else
constexpr bool CUT_TENTH = false;
#endif

size_t varint_put(uint8_t *at, uint64_t value)
{
    size_t used = 0;

    while (value >= 0x80) {
        at[used++] = (uint8_t)(value | 0x80);
        value >>= 7;
    }
    at[used++] = (uint8_t)value;
    return (used);
}

bool varint_get(reader_t *r, uint64_t *value)
{
    uint64_t byte = 0x80;
    uint32_t shift = 0;

    *value = 0;
    while (byte & 0x80) {
        if (r->used == r->len)
            return (false);
        byte = r->at[r->used++];
        if (shift == 63 && byte > (CUT_TENTH ? 0x7FU : 1U))
            return (false);
        *value |= (byte & 0x7F) << shift;
        shift += 7;
    }
    return (true);
}

uint64_t zigzag(int64_t value)
{
    return ((uint64_t)value << 1 ^ (uint64_t)(value >> 63));
}

int64_t unzigzag(uint64_t value)
{
    return ((int64_t)(value >> 1) ^ -(int64_t)(value & 1));
}
