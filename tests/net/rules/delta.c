/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules.h"

constexpr uint32_t TAIL_MOST = 16;

void bump(const net_field_t *f, uint8_t *state)
{
    float small = 0.0F;
    double value = 0.0;
    int64_t q = 0;

    if (f->kind != NET_FIELD_FLOAT) {
        state[f->offset]++;
        return;
    }
    if (f->size == 4) {
        memcpy(&small, state + f->offset, sizeof(small));
        value = small;
    } else
        memcpy(&value, state + f->offset, sizeof(value));
    (void)net_quantize(value, f->scale, &q);
    value = net_dequantize(q + 1, f->scale);
    small = (float)value;
    if (f->size == 4)
        memcpy(state + f->offset, &small, sizeof(small));
    else
        memcpy(state + f->offset, &value, sizeof(value));
}

static int64_t encode_one(world_t *w, uint8_t *out, char *fault)
{
    uint32_t at = 0;
    bool same = world_same(&w->l, w->base, w->now, &at);
    int64_t len = net_delta_encode(&w->l, w->base, w->now, out);

    if (len < 0 || (size_t)len > net_delta_most(&w->l) || (len == 0) != same)
        return (sprintf(fault, "encode of %u fields: %lld, same %d",
            w->l.count, (long long)len, same), -1);
    reach_hit(len ? R_D_CHANGED : R_D_EQUAL);
    if (w->l.count == NET_FIELDS_MOST)
        reach_hit(R_D_WIDE);
    return (len);
}

static bool decoded_same(const world_t *w, const uint8_t *copy, char *fault)
{
    uint32_t at = 0;

    if (!world_same(&w->l, copy, w->now, &at))
        return (sprintf(fault, "decode of %u fields: field %u is not the new "
            "state", w->l.count, at), false);
    return (true);
}

static bool delta_one(rng_t *r, bool mutant, char *fault, world_t *w)
{
    static uint8_t out[RULES_STATE_MOST * 2];
    uint8_t copy[RULES_STATE_MOST];
    uint32_t tail = (uint32_t)rng_below(r, TAIL_MOST);
    int64_t len = 0;

    world_make(r, w, NET_FIELDS_MOST);
    len = encode_one(w, out, fault);
    if (len < 0)
        return (false);
    reach_hit(tail ? R_D_TAIL : R_D_NOTAIL);
    for (uint32_t i = 0; i < tail; i++)
        out[len + i] = (uint8_t)rng_next(r);
    memcpy(copy, w->base, sizeof(copy));
    if (mutant)
        bump(&w->fields[rng_below(r, w->l.count)], copy);
    if (len && net_delta_decode(&w->l, copy, out, (size_t)len + tail) != len)
        return (sprintf(fault, "decode of %lld bytes and %u more is not %lld",
            (long long)len, tail, (long long)len), false);
    return (decoded_same(w, copy, fault));
}

bool rule_delta(rng_t *r, bool mutant, char *fault)
{
    static world_t w;

    for (uint32_t t = 0; t < RULES_TRIES / 4; t++)
        if (!delta_one(r, mutant, fault, &w))
            return (false);
    return (true);
}
