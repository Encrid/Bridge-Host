/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "rules.h"

constexpr uint32_t TAIL_MOST = 16;

static bool quantize_one(rng_t *r, bool mutant, char *fault)
{
    static const double EDGES[] = { -0x1p63, 0x1p63, -0x1p63 - 2048.0, 1e300,
        -1e300 };
    double scale = ldexp(1.0, (int)rng_below(r, 7) - 3);
    double x = (double)((int64_t)rng_below(r, 1ULL << 41) - (1LL << 40));
    uint64_t c = rng_below(r, 5);
    double oracle = 0.0;
    bool refused = false;
    int64_t q = 0;

    if (c == 0)
        x += 0.5;
    if (c == 1)
        x = ldexp(x, 9) + (double)rng_below(r, 1U << 20) / 0x1p20;
    if (c == 2)
        x = EDGES[rng_below(r, 5)];
    if (c == 3)
        x = rng_below(r, 2) ? NAN : INFINITY;
    if (c == 4)
        scale = rng_below(r, 2) ? -scale * (double)rng_below(r, 2) : NAN;
    refused = !(scale > 0.0) || !(x >= -0x1p63 && x < 0x1p63);
    oracle = mutant ? round(x) : nearbyint(x);
    if (net_quantize(x / scale, scale, &q) != (refused ? NET_REFUSED : 0))
        return (sprintf(fault, "quantize of %.17g, scale %g: refused is not "
            "%d", x / scale, scale, refused), false);
    if (refused ? q != 0 : (double)q != oracle)
        return (sprintf(fault, "quantize of %.17g, scale %g: %lld, not %.17g",
            x / scale, scale, (long long)q, refused ? 0.0 : oracle), false);
    if (!refused && fabs(net_dequantize(q, scale) - x / scale) > 0.5 / scale)
        return (sprintf(fault, "dequantize of %lld, scale %g: too far",
            (long long)q, scale), false);
    return (true);
}

bool rule_quantize(rng_t *r, bool mutant, char *fault)
{
    for (uint32_t t = 0; t < RULES_TRIES; t++)
        if (!quantize_one(r, mutant, fault))
            return (false);
    return (true);
}

static void bump(const net_field_t *f, uint8_t *state)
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

static bool delta_one(rng_t *r, bool mutant, char *fault, world_t *w)
{
    static uint8_t out[RULES_STATE_MOST * 2];
    uint8_t copy[RULES_STATE_MOST];
    uint32_t tail = (uint32_t)rng_below(r, TAIL_MOST);
    uint32_t at = 0;
    bool same = false;
    int64_t len = 0;

    world_make(r, w, NET_FIELDS_MOST);
    same = world_same(&w->l, w->base, w->now, &at);
    len = net_delta_encode(&w->l, w->base, w->now, out);
    if (len < 0 || (size_t)len > net_delta_most(&w->l) || (len == 0) != same)
        return (sprintf(fault, "encode of %u fields: %lld, same %d",
            w->l.count, (long long)len, same), false);
    for (uint32_t i = 0; i < tail; i++)
        out[len + i] = (uint8_t)rng_next(r);
    memcpy(copy, w->base, sizeof(copy));
    if (mutant)
        bump(&w->fields[rng_below(r, w->l.count)], copy);
    if (len && net_delta_decode(&w->l, copy, out, (size_t)len + tail) != len)
        return (sprintf(fault, "decode of %lld bytes and %u more is not %lld",
            (long long)len, tail, (long long)len), false);
    if (!world_same(&w->l, copy, w->now, &at))
        return (sprintf(fault, "decode of %u fields: field %u is not the new "
            "state", w->l.count, at), false);
    return (true);
}

bool rule_delta(rng_t *r, bool mutant, char *fault)
{
    static world_t w;

    for (uint32_t t = 0; t < RULES_TRIES / 4; t++)
        if (!delta_one(r, mutant, fault, &w))
            return (false);
    return (true);
}

static size_t put_varint(uint8_t *at, uint64_t value)
{
    size_t used = 0;

    while (value >= 0x80) {
        at[used++] = (uint8_t)(value | 0x80);
        value >>= 7;
    }
    at[used++] = (uint8_t)value;
    return (used);
}

static size_t get_mask(const uint8_t *at, uint64_t *mask)
{
    size_t used = 0;

    *mask = 0;
    do
        *mask |= (uint64_t)(at[used] & 0x7F) << (7 * used);
    while (at[used++] & 0x80);
    return (used);
}

static size_t remask(uint8_t *rec, size_t len, const uint8_t *head,
    size_t head_len)
{
    uint64_t mask = 0;
    size_t used = get_mask(rec, &mask);

    memmove(rec + head_len, rec + used, len - used);
    memcpy(rec, head, head_len);
    return (len - used + head_len);
}

static int masked_float(const world_t *w, const uint8_t *rec)
{
    uint64_t mask = 0;

    (void)get_mask(rec, &mask);
    for (uint32_t i = 0; i < w->l.count; i++)
        if (mask >> i & 1 && w->fields[i].kind == NET_FIELD_FLOAT)
            return ((int)i);
    return (-1);
}

static size_t fault_record(rng_t *r, world_t *w, uint8_t *rec, size_t len)
{
    static const uint8_t LONG[] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
        0x80, 0x80, 0x80, 0x01 };
    static const uint8_t TENTH[] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
        0x80, 0x80, 0x02 };
    uint8_t head[16] = {};
    uint64_t mask = 0;
    uint64_t c = rng_below(r, 6);
    int f = masked_float(w, rec);
    double nan_value = NAN;
    float nan_small = NAN;

    (void)get_mask(rec, &mask);
    if (c == 1 && w->l.count < NET_FIELDS_MOST)
        return (remask(rec, len, head, put_varint(head,
            mask | 1ULL << w->l.count)));
    if (c == 2)
        return (remask(rec, len, head, 1));
    if (c == 3)
        return (remask(rec, len, LONG, sizeof(LONG)));
    if (c == 4)
        return (remask(rec, len, TENTH, sizeof(TENTH)));
    if (c == 5 && f >= 0) {
        if (w->fields[f].size == 4)
            memcpy(w->base + w->fields[f].offset, &nan_small, 4);
        else
            memcpy(w->base + w->fields[f].offset, &nan_value, 8);
        return (len);
    }
    return (rng_below(r, len));
}

static bool refuse_world(rng_t *r, bool mutant, char *fault, world_t *w)
{
    static uint8_t rec[RULES_STATE_MOST * 2];
    uint8_t copy[RULES_STATE_MOST];
    int64_t len = 0;
    size_t cut = 0;

    world_make(r, w, NET_FIELDS_MOST);
    bump(&w->fields[0], w->now);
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
