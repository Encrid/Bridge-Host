/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules.h"

void rng_seed(rng_t *r, uint64_t seed)
{
    r->s = seed ^ 0x9E3779B97F4A7C15ULL;
    if (!r->s)
        r->s = 1;
    for (int i = 0; i < 4; i++)
        (void)rng_next(r);
}

uint64_t rng_next(rng_t *r)
{
    r->s ^= r->s << 13;
    r->s ^= r->s >> 7;
    r->s ^= r->s << 17;
    return (r->s);
}

uint64_t rng_below(rng_t *r, uint64_t n)
{
    return (n ? rng_next(r) % n : 0);
}

size_t put_varint(uint8_t *at, uint64_t value)
{
    size_t used = 0;

    while (value >= 0x80) {
        at[used++] = (uint8_t)(value | 0x80);
        value >>= 7;
    }
    at[used++] = (uint8_t)value;
    return (used);
}

size_t get_mask(const uint8_t *at, uint64_t *mask)
{
    size_t used = 0;

    *mask = 0;
    do
        *mask |= (uint64_t)(at[used] & 0x7F) << (7 * used);
    while (at[used++] & 0x80);
    return (used);
}
