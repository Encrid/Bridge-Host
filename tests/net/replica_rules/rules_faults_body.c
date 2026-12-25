/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules.h"

void fault_base(gram_t *g, uint64_t *x, const draw_t *d)
{
    uint32_t v = (uint32_t)d->step + pick(x, 20);

    v = v > 127 ? 127 : v;
    g->b[STATE_HEADER + 9] = (uint8_t)v;
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: base step %u is not"
        " before step %llu", v, (unsigned long long)d->step);
}

void fault_mask(gram_t *g, [[maybe_unused]] uint64_t *x,
    [[maybe_unused]] const draw_t *d)
{
    g->b[STATE_HEADER + 10] = 3;
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: mask 3 names a type"
        " past type 0");
}

void fault_range(gram_t *g, uint64_t *x, [[maybe_unused]] const draw_t *d)
{
    const uint64_t id = (uint64_t)1 << 32 | pick(x, 100);

    put_u64(&g->b[STATE_HEADER + 1], id);
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: id %llu is outside"
        " the range of 16 entities from index 100", (unsigned long long)id);
}

void fault_delta(gram_t *g, [[maybe_unused]] uint64_t *x,
    [[maybe_unused]] const draw_t *d)
{
    g->b[g->len - 1] = 0x80;
    (void)snprintf(g->text, NET_WHY_MOST, "entry 0: type 0 holds a bad"
        " delta");
}
