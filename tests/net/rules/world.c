/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules.h"

static const double SCALES[] = { 1.0, 2.0, 10.0, 100.0, 1000.0, 0.5 };
static const uint32_t INT_SIZES[] = { 1, 2, 4, 8 };

void world_value(rng_t *r, const net_field_t *f, uint8_t *state)
{
    int64_t k = (int64_t)rng_below(r, 1U << 21) - (1 << 20);
    double value = (double)k / f->scale;
    float small = (float)value;

    if (f->kind != NET_FIELD_FLOAT) {
        for (uint32_t i = 0; i < f->size; i++)
            state[f->offset + i] = (uint8_t)rng_next(r);
        return;
    }
    if (f->size == 4)
        memcpy(state + f->offset, &small, sizeof(small));
    else
        memcpy(state + f->offset, &value, sizeof(value));
}

static net_field_t make_field(rng_t *r, uint32_t offset)
{
    net_field_t f = { .offset = offset };

    f.kind = (enum net_field_kind)(1 + rng_below(r, 3));
    if (f.kind == NET_FIELD_INT)
        f.size = INT_SIZES[rng_below(r, 4)];
    else if (f.kind == NET_FIELD_FLOAT) {
        f.size = rng_below(r, 2) ? 8 : 4;
        f.scale = SCALES[rng_below(r, sizeof(SCALES) / sizeof(*SCALES))];
    } else
        f.size = 1 + (uint32_t)rng_below(r, 8);
    return (f);
}

void world_make(rng_t *r, world_t *w, uint32_t most)
{
    uint32_t at = 0;
    uint32_t count = 1 + (uint32_t)rng_below(r, most);

    if (rng_below(r, 4) == 0)
        count = most;
    memset(w, 0, sizeof(*w));
    for (uint32_t i = 0; i < count; i++) {
        at += (uint32_t)rng_below(r, 4);
        w->fields[i] = make_field(r, at);
        at += w->fields[i].size;
    }
    w->l = (net_layout_t){ w->fields, count, at + (uint32_t)rng_below(r, 4) };
    for (uint32_t i = 0; i < count; i++) {
        world_value(r, &w->fields[i], w->base);
        if (rng_below(r, 2))
            world_value(r, &w->fields[i], w->now);
        else
            memcpy(w->now + w->fields[i].offset, w->base + w->fields[i].offset,
                w->fields[i].size);
    }
}
