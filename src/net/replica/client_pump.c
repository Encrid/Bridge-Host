/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"

static int receive_all(net_client_t *c)
{
    char why[NET_WHY_MOST] = "";
    uint32_t from = 0;
    int64_t got = 1;

    for (uint32_t i = 0; i < RECEIVE_MOST && got > 0; i++) {
        got = c->s.t.receive(c->s.t.ud, &from, c->s.datagram, c->s.mtu);
        if (got > 0 && from != c->server)
            c->counts.dropped++;
        else if (got > 0)
            (void)net_client_take(c, (net_datagram_t){ c->s.datagram,
                (size_t)got }, why);
    }
    return (got < 0 ? NET_REFUSED : 0);
}

static int flush(net_client_t *c, uint16_t n)
{
    uint8_t *g = c->s.datagram;
    const size_t len = ACK_HEADER + (size_t)n * ACK_ENTRY;

    g[0] = NET_REPLICA_VERSION;
    g[1] = KIND_ACKS;
    put_u16(g + 2, n);
    c->counts.sent++;
    c->counts.bytes += len;
    return (c->s.t.send(c->s.t.ud, c->server, g, len) < 0 ? NET_REFUSED : 0);
}

static int send_acks(net_client_t *c)
{
    uint8_t *g = c->s.datagram;
    uint16_t n = 0;
    int result = 0;

    for (uint32_t i = 0; i < c->s.count; i++) {
        if (!c->places[i].ack)
            continue;
        if (ACK_HEADER + (n + 1ULL) * ACK_ENTRY > c->s.mtu) {
            result |= flush(c, n);
            n = 0;
        }
        put_u64(g + ACK_HEADER + (size_t)n * ACK_ENTRY, c->places[i].id);
        put_u64(g + ACK_HEADER + (size_t)n * ACK_ENTRY + sizeof(uint64_t),
            c->places[i].newest);
        c->places[i].ack = false;
        n++;
    }
    if (n)
        result |= flush(c, n);
    return (result);
}

int net_client_pump(net_client_t *c)
{
    const int got = receive_all(c);

    return (send_acks(c) | got);
}

void net_client_get_counts(const net_client_t *c, net_counts_t *n)
{
    *n = c->counts;
}
