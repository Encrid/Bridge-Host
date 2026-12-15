/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "replica.h"

int client_refuse(take_t *k, const char *fault, ...)
{
    char line[NET_WHY_MOST] = "";
    va_list list;

    va_start(list, fault);
    vsnprintf(line, sizeof(line), fault, list);
    va_end(list);
    snprintf(k->why, NET_WHY_MOST, "entry %u: %s", k->entry, line);
    return (NET_REFUSED);
}

static int check_place(net_client_t *c, take_t *k)
{
    const place_t *p = &c->places[k->slot];

    if (!k->apply && p->mark == c->takes)
        return (client_refuse(k, "id %llu comes twice",
            (unsigned long long)k->id));
    if (k->step <= p->newest)
        return (client_refuse(k, "step %llu is not past step %llu of the id",
            (unsigned long long)k->step, (unsigned long long)p->newest));
    if (p->alive && p->id != k->id)
        return (client_refuse(k, "id %llu, while the client holds id %llu",
            (unsigned long long)k->id, (unsigned long long)p->id));
    c->places[k->slot].mark = c->takes;
    return (0);
}

static int take_gone(net_client_t *c, take_t *k)
{
    place_t *p = &c->places[k->slot];

    if (!k->apply)
        return (0);
    ring_clear(&c->s, client_ring(c, k->slot), &p->next);
    *p = (place_t){ .id = k->id, .newest = k->step, .world = p->world,
        .mark = p->mark, .dirty = true, .ack = true };
    return (0);
}

int client_entry(net_client_t *c, take_t *k)
{
    reader_t *r = &k->r;
    uint8_t kind = 0;

    if (r->len - r->used < GONE_ENTRY)
        return (client_refuse(k, "it ends past the datagram"));
    kind = r->at[r->used];
    k->id = get_u64(r->at + r->used + 1);
    r->used += GONE_ENTRY;
    if (!shape_slot(&c->s, k->id, &k->slot))
        return (client_refuse(k, "id %llu is outside the range of %u entities "
            "from index %u", (unsigned long long)k->id, c->s.count,
            c->s.first));
    if (check_place(c, k))
        return (NET_REFUSED);
    if (kind == ENTRY_GONE)
        return (take_gone(c, k));
    if (kind == ENTRY_STATE)
        return (client_state(c, k));
    return (client_refuse(k, "kind %u is no kind of entry", kind));
}

uint8_t *client_ring(const net_client_t *c, uint32_t slot)
{
    return (c->rings + (size_t)slot * c->s.baselines
        * (sizeof(uint64_t) + c->s.record));
}
