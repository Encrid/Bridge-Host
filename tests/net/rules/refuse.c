/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules.h"

static void change_first(world_t *w)
{
    const net_field_t *f = &w->fields[0];

    memcpy(w->now + f->offset, w->base + f->offset, f->size);
    bump(f, w->now);
}

static bool refuse_world(rng_t *r, bool mutant, char *fault, world_t *w)
{
    static uint8_t rec[RULES_STATE_MOST * 2];
    uint8_t copy[RULES_STATE_MOST];
    int64_t len = 0;
    size_t cut = 0;

    world_make(r, w, NET_FIELDS_MOST);
    change_first(w);
    len = net_delta_encode(&w->l, w->base, w->now, rec);
    if (len <= 0)
        return (sprintf(fault, "encode of a changed state: %lld",
            (long long)len), false);
    cut = mutant ? (size_t)len : fault_record(r, w, rec, (size_t)len);
    memcpy(copy, w->base, sizeof(copy));
    if (net_delta_decode(&w->l, w->base, rec, cut) != NET_REFUSED)
        return (sprintf(fault, "decode of a faulted record of %zu bytes is "
            "not refused", cut), false);
    if (memcmp(copy, w->base, sizeof(copy)))
        return (sprintf(fault, "a refused decode changed the state"), false);
    return (true);
}

static bool refuse_small(rng_t *r, bool mutant, char *fault)
{
    net_field_t f = { .scale = 1e-30, .size = 4, .kind = NET_FIELD_FLOAT };
    net_layout_t l = { &f, 1, 4 };
    uint8_t rec[16] = { 0x01 };
    uint64_t q = (1ULL << 40) + rng_below(r, 1ULL << 61);
    float state = 0.0F;
    size_t len = 1 + put_varint(rec + 1, (mutant ? 1 : q) << 1);

    if (!mutant)
        reach_hit(R_R_LARGE);
    if (net_delta_decode(&l, &state, rec, len) != NET_REFUSED)
        return (sprintf(fault, "decode of a float of 4 bytes to %llu over "
            "1e-30 is not refused", (unsigned long long)q), false);
    if (state != 0.0F)
        return (sprintf(fault, "a refused decode changed the float"), false);
    return (true);
}

bool rule_refuse(rng_t *r, bool mutant, char *fault)
{
    static world_t w;

    for (uint32_t t = 0; t < RULES_TRIES / 2; t++)
        if (!refuse_world(r, mutant, fault, &w) || !refuse_small(r, mutant,
            fault))
            return (false);
    return (true);
}
