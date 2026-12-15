/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

static const uint8_t *find_base(const net_client_t *c, const take_t *k,
    uint64_t base)
{
    const place_t *p = &c->places[k->slot];
    uint32_t at = 0;

    if (!base)
        return (c->s.zeros);
    if (p->id != k->id || !p->alive
        || !ring_find(&c->s, client_ring(c, k->slot), base, &at))
        return (nullptr);
    return (shape_kept(&c->s, client_ring(c, k->slot), at)
        + sizeof(uint64_t));
}

static int take_deltas(const net_client_t *c, take_t *k, uint64_t mask)
{
    int64_t got = 0;

    for (uint32_t t = 0; t < c->s.types; t++) {
        if (!(mask >> t & 1))
            continue;
        got = net_delta_decode(&c->s.kinds[t].layout,
            c->s.scratch + c->s.kinds[t].at, k->r.at + k->r.used,
            k->r.len - k->r.used);
        if (got < 0)
            return (client_refuse(k, "type %u holds a bad delta", t));
        k->r.used += (size_t)got;
    }
    return (0);
}

static void keep_state(net_client_t *c, const take_t *k)
{
    place_t *p = &c->places[k->slot];
    uint8_t *ring = client_ring(c, k->slot);

    if (p->id != k->id || !p->alive)
        ring_clear(&c->s, ring, &p->next);
    memcpy(ring_push(&c->s, ring, &p->next, k->step), c->s.scratch,
        c->s.record);
    p->id = k->id;
    p->newest = k->step;
    p->alive = true;
    p->dirty = true;
    p->ack = true;
}

static int take_varints(const net_client_t *c, take_t *k, uint64_t *base,
    uint64_t *mask)
{
    if (!varint_get(&k->r, base) || !varint_get(&k->r, mask))
        return (client_refuse(k, "it ends inside a varint"));
    if (*mask >> c->s.types)
        return (client_refuse(k, "mask %llu names a type past type %u",
            (unsigned long long)*mask, c->s.types - 1));
    if (*base >= k->step)
        return (client_refuse(k, "base step %llu is not before step %llu",
            (unsigned long long)*base, (unsigned long long)k->step));
    return (0);
}

int client_state(net_client_t *c, take_t *k)
{
    uint64_t base = 0;
    uint64_t mask = 0;
    const uint8_t *from = nullptr;

    if (take_varints(c, k, &base, &mask))
        return (NET_REFUSED);
    from = find_base(c, k, base);
    if (!from)
        return (client_refuse(k, "no state of step %llu to decode against",
            (unsigned long long)base));
    memcpy(c->s.scratch, from, c->s.record);
    if (take_deltas(c, k, mask))
        return (NET_REFUSED);
    if (k->apply)
        keep_state(c, k);
    return (0);
}
