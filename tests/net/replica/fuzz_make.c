/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"
#include "rig.h"

uint64_t fuzz_next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

static uint64_t pick_value(fuzz_t *z, size_t at, size_t width)
{
    constexpr uint64_t EDGES = 8;
    const uint64_t n = fuzz_next(&z->x) % (EDGES + 1);
    uint64_t was = 0;

    for (size_t i = 0; i < width && at + i < z->len; i++)
        was |= (uint64_t)z->bytes[at + i] << (8 * i);
    if (n == EDGES)
        return (fuzz_next(&z->x));
    return ((const uint64_t[EDGES]){ 0, 1, was - 1, was + 1, UINT16_MAX,
        UINT32_MAX, UINT64_MAX, (uint64_t)1 << 63 }[n]);
}

static uint64_t make_id(const rig_t *r, uint64_t *x)
{
    const net_replica_config_t *c = &r->sc.replica;
    const uint64_t pick = fuzz_next(x) % 4;
    uint64_t index = c->first + fuzz_next(x) % (c->count + !c->count);
    uint64_t generation = 1 + fuzz_next(x) % 1000;

    if (pick == 0)
        index = (uint64_t)c->first + c->count + fuzz_next(x) % 1000;
    if (pick == 1)
        index = c->first ? fuzz_next(x) % c->first : UINT32_MAX;
    generation = pick == 2 ? 0 : generation;
    generation = pick == 3 ? UINT32_MAX : generation;
    return (generation << 32 | (uint32_t)index);
}

static void put_value(fuzz_t *z, size_t at, size_t width, uint64_t value)
{
    for (size_t i = 0; i < width && at + i < z->len; i++)
        z->bytes[at + i] = (uint8_t)(value >> (8 * i));
}

void fuzz_field(const rig_t *r, fuzz_t *z, bool acks)
{
    static const size_t AT[2][4] = { { 1, 2, STATE_HEADER + 1, 4 },
        { 1, 2, ACK_HEADER, ACK_HEADER + 8 } };
    static const size_t WIDTH[4] = { 1, 2, 8, 8 };
    const uint32_t k = z->kind - FUZZ_KIND;
    const size_t entries = z->len > ACK_HEADER ? (z->len - ACK_HEADER)
        / ACK_ENTRY : 0;
    size_t at = AT[acks][k];
    uint64_t value = fuzz_next(&z->x);

    if (acks && k >= 2)
        at += ACK_ENTRY * (size_t)(value % (entries + !entries));
    if (!acks && k == 0 && value >> 32 & 1)
        at = STATE_HEADER;
    if (k == 2)
        value = make_id(r, &z->x);
    if (k == 1 || k == 3)
        value = pick_value(z, at, WIDTH[k]);
    put_value(z, at, WIDTH[k], value);
}
