/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <string.h>

#include "rules.h"

static size_t remask(uint8_t *rec, size_t len, const uint8_t *head,
    size_t head_len)
{
    uint64_t mask = 0;
    size_t used = get_mask(rec, &mask);

    memmove(rec + head_len, rec + used, len - used);
    memcpy(rec, head, head_len);
    return (len - used + head_len);
}

static bool set_nan(world_t *w, const uint8_t *rec)
{
    uint64_t mask = 0;
    double nan_value = NAN;
    float nan_small = NAN;

    (void)get_mask(rec, &mask);
    for (uint32_t i = 0; i < w->l.count; i++) {
        if (!(mask >> i & 1) || w->fields[i].kind != NET_FIELD_FLOAT)
            continue;
        if (w->fields[i].size == 4)
            memcpy(w->base + w->fields[i].offset, &nan_small, 4);
        else
            memcpy(w->base + w->fields[i].offset, &nan_value, 8);
        return (true);
    }
    return (false);
}

static size_t fault_head(const world_t *w, uint8_t *rec, size_t len,
    uint64_t c)
{
    static const uint8_t LONG[] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
        0x80, 0x80, 0x80, 0x01 };
    static const uint8_t TENTH[] = { 0x81, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
        0x80, 0x80, 0x02 };
    uint8_t head[16] = {};
    uint64_t mask = 0;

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
    return (0);
}

size_t fault_record(rng_t *r, world_t *w, uint8_t *rec, size_t len)
{
    uint64_t c = rng_below(r, 6);
    size_t used = fault_head(w, rec, len, c);

    if (used)
        return (reach_hit(R_R_CUT + (uint32_t)c), used);
    if (c == 5 && set_nan(w, rec))
        return (reach_hit(R_R_NAN), len);
    return (reach_hit(R_R_CUT), rng_below(r, len));
}
