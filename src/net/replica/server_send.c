/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

static void mark_sent(net_server_t *s, uint32_t client, uint32_t slot)
{
    seat_t *e = server_seat(s, client, slot);
    uint8_t *to = nullptr;

    e->last = s->step;
    if (e->left)
        return;
    e->held = s->spots[slot].id;
    to = ring_push(&s->s, server_ring(s, client, slot), &e->next, s->step);
    memcpy(to, s->now + (size_t)slot * s->s.record, s->s.record);
    e->newer += e->newer < UINT32_MAX;
}

static size_t put_entries(net_server_t *s, uint32_t client, uint32_t n,
    uint32_t d)
{
    uint8_t *g = s->s.datagram;
    size_t used = STATE_HEADER;
    uint32_t slot = 0;
    int64_t bytes = 0;

    for (uint32_t i = 0; i < n; i++) {
        if (s->candidates[i].datagram != d)
            continue;
        (void)shape_slot(&s->s, s->candidates[i].id, &slot);
        bytes = server_entry(s, client, slot, s->s.entry);
        memcpy(g + used, s->s.entry, (size_t)bytes);
        used += (size_t)bytes;
        put_u16(g + 2, (uint16_t)(get_u16(g + 2) + 1));
        mark_sent(s, client, slot);
    }
    return (used);
}

static int send_one(net_server_t *s, uint32_t client, uint32_t n,
    uint32_t d)
{
    uint8_t *g = s->s.datagram;
    size_t used = 0;

    g[0] = NET_REPLICA_VERSION;
    g[1] = KIND_STATES;
    put_u16(g + 2, 0);
    put_u64(g + 4, s->step);
    used = put_entries(s, client, n, d);
    s->counts.sent++;
    s->counts.bytes += used;
    return (s->s.t.send(s->s.t.ud, client, g, used) < 0 ? NET_REFUSED : 0);
}

int server_send(net_server_t *s, uint32_t client, uint32_t n)
{
    uint32_t datagrams = 0;

    for (uint32_t i = 0; i < n; i++)
        if (s->candidates[i].datagram < NET_TOO_LARGE
            && s->candidates[i].datagram >= datagrams)
            datagrams = s->candidates[i].datagram + 1;
    for (uint32_t d = 0; d < datagrams; d++)
        if (send_one(s, client, n, d))
            return (NET_REFUSED);
    return (0);
}
