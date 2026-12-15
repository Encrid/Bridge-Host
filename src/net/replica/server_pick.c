/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "replica.h"

static bool is_relevant(const net_server_t *s, uint32_t client, uint64_t id)
{
    return (id && (!s->c.relevant || s->c.relevant(s->c.ud, client, id)));
}

static bool needs_state(const net_server_t *s, uint32_t slot,
    const seat_t *e)
{
    return (!e->held || !e->acked || s->spots[slot].changed > e->acked);
}

static int64_t pick_one(net_server_t *s, uint32_t client, uint32_t slot,
    uint32_t n)
{
    seat_t *e = server_seat(s, client, slot);
    const uint64_t id = s->spots[slot].id;
    const uint64_t want = is_relevant(s, client, id) ? id : 0;
    int64_t bytes = 0;

    if (!e->left && e->held && e->held != want)
        e->left = s->step;
    if (!e->left && (!want || !needs_state(s, slot, e)))
        return (0);
    bytes = server_entry(s, client, slot, s->s.entry);
    if (bytes < 0)
        return (NET_REFUSED);
    s->candidates[n] = (net_candidate_t){ .id = e->left ? e->held : want,
        .last_sent = e->last, .importance = s->c.importance,
        .bytes = (uint32_t)bytes };
    return (1);
}

int64_t server_pick(net_server_t *s, uint32_t client, char *why)
{
    uint32_t n = 0;
    int64_t got = 0;

    for (uint32_t i = 0; i < s->s.count; i++) {
        got = pick_one(s, client, i, n);
        if (got < 0) {
            snprintf(why, NET_WHY_MOST, "entity %llu: a float of its state is "
                "not a number", (unsigned long long)s->spots[i].id);
            return (NET_REFUSED);
        }
        n += (uint32_t)got;
    }
    return (n);
}
