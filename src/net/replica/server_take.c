/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "replica.h"

static bool check_entries(const net_server_t *s, const uint8_t *g,
    uint16_t count, char *why)
{
    uint32_t slot = 0;
    uint64_t id = 0;

    for (uint16_t i = 0; i < count; i++) {
        id = get_u64(g + ACK_HEADER + (size_t)i * ACK_ENTRY);
        if (!shape_slot(&s->s, id, &slot))
            return (replica_say(why, "ack %u: id %llu is outside the range of "
                "%u entities from index %u", i, (unsigned long long)id,
                s->s.count, s->s.first));
    }
    return (true);
}

static bool check_acks(const net_server_t *s, uint32_t client,
    net_datagram_t d, char *why)
{
    const uint8_t *g = d.at;

    if (client >= s->c.clients)
        return (replica_say(why, "client %u: from 0 to %u", client,
            s->c.clients - 1));
    if (d.len < ACK_HEADER || g[0] != NET_REPLICA_VERSION
        || g[1] != KIND_ACKS)
        return (replica_say(why, "the datagram of %zu bytes holds no acks of "
            "version %u", d.len, NET_REPLICA_VERSION));
    if (!get_u16(g + 2) || d.len != ACK_HEADER + get_u16(g + 2) * ACK_ENTRY)
        return (replica_say(why, "the datagram holds %zu bytes for %u acks",
            d.len, get_u16(g + 2)));
    return (check_entries(s, g, get_u16(g + 2), why));
}

static void take_state(net_server_t *s, uint32_t client, uint32_t slot,
    uint64_t step)
{
    seat_t *e = server_seat(s, client, slot);
    uint8_t *ring = server_ring(s, client, slot);
    uint32_t k = 0;

    if (step <= e->acked || !ring_find(&s->s, ring, step, &k))
        return;
    memcpy(s->base + ((size_t)client * s->s.count + slot) * s->s.record,
        shape_kept(&s->s, ring, k) + sizeof(uint64_t), s->s.record);
    e->acked = step;
    e->newer = ring_newer(&s->s, ring, step);
}

static void take_ack(net_server_t *s, uint32_t client, const uint8_t *at)
{
    const uint64_t id = get_u64(at);
    const uint64_t step = get_u64(at + sizeof(uint64_t));
    uint32_t slot = 0;
    seat_t *e = nullptr;

    (void)shape_slot(&s->s, id, &slot);
    e = server_seat(s, client, slot);
    if (e->held != id || (e->left && step < e->left))
        return;
    if (!e->left) {
        take_state(s, client, slot, step);
        return;
    }
    *e = (seat_t){};
    ring_clear(&s->s, server_ring(s, client, slot), &e->next);
}

int net_server_take(net_server_t *s, uint32_t client, net_datagram_t d,
    char *why)
{
    const uint8_t *g = d.at;

    if (!check_acks(s, client, d, why)) {
        s->counts.dropped++;
        return (NET_REFUSED);
    }
    for (uint16_t i = 0; i < get_u16(g + 2); i++)
        take_ack(s, client, g + ACK_HEADER + (size_t)i * ACK_ENTRY);
    s->counts.received++;
    return (0);
}
