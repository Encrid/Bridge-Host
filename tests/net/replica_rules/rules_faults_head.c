/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules.h"

void fault_short(gram_t *g, uint64_t *x, [[maybe_unused]] const draw_t *d)
{
    g->len = pick(x, STATE_HEADER);
    (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds %zu bytes:"
        " a header needs 12", g->len);
}

void fault_version(gram_t *g, uint64_t *x, [[maybe_unused]] const draw_t *d)
{
    const uint32_t v = 2 + pick(x, 254);

    g->b[0] = (uint8_t)v;
    (void)snprintf(g->text, NET_WHY_MOST, "version %u: this part reads"
        " version 1", v);
}

void fault_kind(gram_t *g, [[maybe_unused]] uint64_t *x,
    [[maybe_unused]] const draw_t *d)
{
    g->b[1] = KIND_ACKS;
    (void)snprintf(g->text, NET_WHY_MOST, "kind 2: a client takes states,"
        " of kind 1");
}

void fault_empty(gram_t *g, [[maybe_unused]] uint64_t *x, const draw_t *d)
{
    g->b[2] = 0;
    g->len = STATE_HEADER;
    (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds 0 entries"
        " of step %llu: each from 1", (unsigned long long)d->step);
}

void fault_zero(gram_t *g, [[maybe_unused]] uint64_t *x,
    [[maybe_unused]] const draw_t *d)
{
    put_u64(&g->b[4], 0);
    (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds 1 entries"
        " of step 0: each from 1");
}
