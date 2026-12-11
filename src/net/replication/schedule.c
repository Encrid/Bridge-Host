/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "replication.h"

static uint64_t get_priority(const net_candidate_t *c, uint64_t step)
{
    uint64_t age = 0;

    if (step > c->last_sent)
        age = step - c->last_sent;
    if (age > UINT32_MAX)
        age = UINT32_MAX;
    return (age * c->importance);
}

static int order(uint64_t a, uint64_t b)
{
    return ((a > b) - (a < b));
}

static int compare(const void *one, const void *two)
{
    const net_candidate_t *a = one;
    const net_candidate_t *b = two;
    int found = order(b->priority, a->priority);

    if (!found)
        found = order(a->id, b->id);
    if (!found)
        found = order(a->bytes, b->bytes);
    if (!found)
        found = order(a->importance, b->importance);
    if (!found)
        found = order(a->last_sent, b->last_sent);
    return (found);
}

static uint32_t place(fill_t *f, const net_budget_t *b, uint32_t bytes)
{
    if (bytes > b->mtu - b->header)
        return (NET_TOO_LARGE);
    if (f->datagrams && bytes <= f->room && f->spent + bytes <= b->budget) {
        f->room -= bytes;
        f->spent += bytes;
        return (f->datagrams - 1);
    }
    if (f->spent + b->header + bytes > b->budget)
        return (NET_HELD);
    f->spent += b->header + bytes;
    f->room = b->mtu - b->header - bytes;
    return (f->datagrams++);
}

int64_t net_schedule(net_candidate_t *c, uint32_t count,
    const net_budget_t *b)
{
    fill_t f = {};
    int64_t sent = 0;

    if (b->mtu > NET_MTU_MOST || b->header >= b->mtu)
        return (NET_REFUSED);
    for (uint32_t i = 0; i < count; i++)
        c[i].priority = get_priority(&c[i], b->step);
    if (count)
        qsort(c, count, sizeof(*c), compare);
    for (uint32_t i = 0; i < count; i++) {
        c[i].datagram = place(&f, b, c[i].bytes);
        sent += c[i].datagram < NET_TOO_LARGE;
    }
    return (sent);
}
