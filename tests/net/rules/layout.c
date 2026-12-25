/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "rules.h"

static const char *const COUNT_TEXT = "count is %u: from 1 to %u";
static const char *const KIND_TEXT = "field %u: kind %u of %u bytes, scale %g";
static const char *const BYTES_TEXT = "field %u: bytes %u to %u, out of order "
    "or past %u";

static void trigger_field(rng_t *r, net_field_t *f, uint64_t c)
{
    static const uint32_t BAD_INT[] = { 0, 3, 5, 6, 7, 16 };
    static const uint32_t BAD_FLOAT[] = { 0, 1, 2, 3, 16 };
    static const double BAD_SCALE[] = { 0.0, -1.0, INFINITY, -INFINITY };

    if (c == 2)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_INT,
            .size = BAD_INT[rng_below(r, 6)] };
    if (c == 3)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_FLOAT,
            .size = BAD_FLOAT[rng_below(r, 5)], .scale = 100.0 };
    if (c == 4)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_FLOAT,
            .size = rng_below(r, 2) ? 4 : 8, .scale = BAD_SCALE[rng_below(r,
            4)] };
    if (c == 5)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_BYTES };
    if (c == 6)
        *f = (net_field_t){ .offset = f->offset, .size = f->size,
            .kind = (enum net_field_kind)(rng_below(r, 2) ? 0 : 4
            + rng_below(r, 252)) };
}

static void trigger_bytes(rng_t *r, world_t *w, uint32_t i, char *text)
{
    net_field_t *f = &w->fields[i ? i : w->l.count - 1];
    uint32_t from = 0;

    if (i) {
        from = w->fields[i - 1].offset + w->fields[i - 1].size;
        f->offset = (uint32_t)rng_below(r, from);
    } else
        w->l.size = f->offset + (uint32_t)rng_below(r, f->size);
    (void)snprintf(text, NET_WHY_MOST, BYTES_TEXT, i ? i : w->l.count - 1,
        f->offset, f->offset + f->size, w->l.size);
}

static void trigger(rng_t *r, world_t *w, char *text, bool mutant)
{
    uint64_t c = mutant ? 0 : rng_below(r, 9);
    uint32_t i = mutant ? 0 : (uint32_t)rng_below(r, w->l.count);
    net_field_t *f = &w->fields[i];

    if (c == 1)
        w->l.count = NET_FIELDS_MOST + 1 + (uint32_t)rng_below(r, 1000);
    if (c == 0 && !mutant)
        w->l.count = 0;
    if (c <= 1)
        (void)snprintf(text, NET_WHY_MOST, COUNT_TEXT, mutant ? 0
            : w->l.count, NET_FIELDS_MOST);
    if (c >= 2 && c <= 6) {
        trigger_field(r, f, c);
        (void)snprintf(text, NET_WHY_MOST, KIND_TEXT, i, f->kind, f->size,
            f->scale);
    }
    if (c >= 7)
        trigger_bytes(r, w, c == 7 ? i : 0, text);
    if (!mutant)
        reach_hit(R_L_COUNT0 + (uint32_t)(c == 7 && !i ? 8 : c));
}

static bool layout_one(rng_t *r, bool mutant, char *fault, world_t *w)
{
    char text[NET_WHY_MOST] = "";
    char why[NET_WHY_MOST] = "";
    net_field_t copy[NET_FIELDS_MOST];
    size_t most = 10;

    world_make(r, w, NET_FIELDS_MOST);
    for (uint32_t i = 0; i < w->l.count; i++)
        most += w->fields[i].kind == NET_FIELD_BYTES ? w->fields[i].size : 10;
    if (net_layout_check(&w->l, why) || net_delta_most(&w->l) != most)
        return (sprintf(fault, "a valid layout of %u fields: '%s', most %zu",
            w->l.count, why, net_delta_most(&w->l)), false);
    trigger(r, w, text, mutant);
    reach_hit(strstr(text, "scale inf") ? R_L_INF : R_COUNT);
    memcpy(copy, w->fields, sizeof(copy));
    if (net_layout_check(&w->l, why) != NET_REFUSED || strcmp(why, text))
        return (sprintf(fault, "layout gives '%s', not '%s'", why, text),
            false);
    if (memcmp(copy, w->fields, sizeof(copy)))
        return (sprintf(fault, "a refused layout changed"), false);
    return (true);
}

bool rule_layout(rng_t *r, bool mutant, char *fault)
{
    static world_t w;

    for (uint32_t t = 0; t < RULES_TRIES / 2; t++)
        if (!layout_one(r, mutant, fault, &w))
            return (false);
    return (true);
}
