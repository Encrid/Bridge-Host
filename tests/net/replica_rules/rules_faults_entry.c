/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules.h"

void fault_past(gram_t *g, uint64_t *x, const draw_t *d)
{
    for (uint32_t i = 0; i < d->extra; i++)
        g->b[g->len++] = (uint8_t)next(x);
    (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds %u bytes"
        " past its 1 entries", d->extra);
}

void fault_twice(gram_t *g, uint64_t *x, const draw_t *d)
{
    g->b[2] = 2;
    gram_entry(g, d->id, 0, 1 + (int)pick(x, 60));
    (void)snprintf(g->text, NET_WHY_MOST, "entry 1: id %llu comes twice",
        (unsigned long long)d->id);
}

void fault_entry(gram_t *g, uint64_t *x, [[maybe_unused]] const draw_t *d)
{
    const uint32_t v = 3 + pick(x, 253);

    g->b[STATE_HEADER] = (uint8_t)v;
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: kind %u is no kind"
        " of entry", v);
}

void fault_ends(gram_t *g, uint64_t *x, [[maybe_unused]] const draw_t *d)
{
    g->len = STATE_HEADER + 1 + pick(x, 8);
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: it ends past the"
        " datagram");
}

void fault_varint(gram_t *g, [[maybe_unused]] uint64_t *x,
    [[maybe_unused]] const draw_t *d)
{
    g->len = STATE_HEADER + 9;
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: it ends inside a"
        " varint");
}
