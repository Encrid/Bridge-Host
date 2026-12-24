/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules.h"

static int key(const net_candidate_t *a, const net_candidate_t *b, bool rise)
{
    if (a->priority != b->priority)
        return ((a->priority < b->priority) != rise ? 1 : -1);
    if (a->id != b->id)
        return (a->id > b->id ? 1 : -1);
    if (a->bytes != b->bytes)
        return (a->bytes > b->bytes ? 1 : -1);
    if (a->importance != b->importance)
        return (a->importance > b->importance ? 1 : -1);
    if (a->last_sent != b->last_sent)
        return (a->last_sent > b->last_sent ? 1 : -1);
    return (0);
}

static bool find_item(const net_candidate_t *in, const net_candidate_t *one,
    uint32_t count, bool *used)
{
    for (uint32_t j = 0; j < count; j++) {
        if (used[j] || in[j].id != one->id || in[j].bytes != one->bytes
            || in[j].importance != one->importance
            || in[j].last_sent != one->last_sent)
            continue;
        used[j] = true;
        return (true);
    }
    return (false);
}

static bool same_items(const plan_t *p)
{
    bool used[CANDIDATES_MOST] = {};

    for (uint32_t i = 0; i < p->count; i++)
        if (!find_item(p->in, &p->out[i], p->count, used))
            return (false);
    return (true);
}

static bool place_ok(const net_candidate_t *c, const net_budget_t *b,
    room_t *f)
{
    const uint32_t free = b->mtu - b->header;
    const bool fits = f->open && c->bytes <= f->room
        && f->spent + c->bytes <= b->budget;

    if (c->datagram == NET_TOO_LARGE)
        return (c->bytes > free);
    if (c->bytes > free)
        return (false);
    if (!fits && f->spent + b->header + c->bytes > b->budget)
        return (c->datagram == NET_HELD);
    if (!fits) {
        f->spent += b->header;
        f->room = free;
        f->open++;
    }
    f->room -= c->bytes;
    f->spent += c->bytes;
    return (c->datagram == f->open - 1);
}

bool plan_check(plan_t *p, bool mutant, char *fault)
{
    const net_candidate_t *out = p->out;
    room_t f = {};

    if (!same_items(p))
        return (sprintf(fault, "schedule lost or changed an entity"), false);
    for (uint32_t i = 0; i < p->count; i++) {
        if (out[i].priority != priority(&out[i], p->b.step))
            return (sprintf(fault, "entity %u: priority %llu", i,
                (unsigned long long)out[i].priority), false);
        if (i && key(&out[i - 1], &out[i], mutant) > 0)
            return (sprintf(fault, "entity %u: out of order", i), false);
        if (!place_ok(&out[i], &p->b, &f))
            return (sprintf(fault, "entity %u of %u bytes: datagram %u, spent "
                "%llu", i, out[i].bytes, out[i].datagram,
                (unsigned long long)f.spent), false);
    }
    return (true);
}
