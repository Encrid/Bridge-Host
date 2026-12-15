/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "replica.h"
#include "rig.h"

uint64_t rig_client_print(const net_client_t *c, const fake_t *w)
{
    uint64_t h = fake_hash(&w->s, sizeof(w->s), 1);

    h = fake_hash(c->places, (size_t)c->s.count * sizeof(place_t), h);
    h = fake_hash(c->rings, (size_t)c->s.count * c->s.baselines
        * (sizeof(uint64_t) + c->s.record), h);
    h = fake_hash(&c->top, sizeof(c->top), h);
    h = fake_hash(&c->taken, sizeof(c->taken), h);
    return (fake_hash(&c->at, sizeof(c->at), h));
}

uint64_t rig_server_print(const net_server_t *s)
{
    const size_t seats = (size_t)s->c.clients * s->s.count;
    uint64_t h = fake_hash(s->seats, seats * sizeof(seat_t), 1);

    h = fake_hash(s->base, seats * s->s.record, h);
    return (fake_hash(s->rings, seats * s->s.baselines * (sizeof(uint64_t)
        + s->s.record), h));
}

static uint32_t forge_client(rig_t *r, const uint8_t *bytes, size_t len)
{
    fake_t w = {};
    const net_world_t calls = fake_world(&w);
    const net_transport_t t = pipe_end(&r->ends[0]);
    char why[NET_WHY_MOST] = "";
    net_client_t *c = net_client_open(&r->cc, &calls, &t, why);
    uint64_t before = 0;
    uint32_t got = 3;

    if (c) {
        rig_replay(r, c);
        before = rig_client_print(c, &w);
        got = net_client_take(c, (net_datagram_t){ bytes, len }, why) != 0;
        (void)net_client_apply(c, nullptr, 0, why);
        w.s.tick += r->spoil;
        got += got && rig_client_print(c, &w) != before;
    }
    net_client_close(c);
    return (got);
}

static uint32_t forge_server(rig_t *r, const uint8_t *bytes, size_t len)
{
    char why[NET_WHY_MOST] = "";
    const uint64_t before = rig_server_print(r->server);

    if (!net_server_take(r->server, 0, (net_datagram_t){ bytes, len }, why))
        return (0);
    r->server->seats[0].last += r->spoil;
    return (1 + (rig_server_print(r->server) != before));
}

void rig_forge(rig_t *r, bool acks)
{
    const packet_t *p = acks ? &r->pipe.ack : &r->pipe.log[r->pipe.logged
        - (r->pipe.logged > 0)];
    static const uint8_t VALUES[] = { 0x00, 0x01, 0x7F, 0x80, 0xFF };
    uint32_t tally[4] = {};
    uint8_t forged[PIPE_BYTES];

    for (size_t at = 0; at < p->len; at++)
        for (uint32_t v = 0; v < sizeof(VALUES) + 2; v++) {
            memcpy(forged, p->bytes, p->len);
            forged[at] = rig_forge_value(VALUES, sizeof(VALUES), v,
                p->bytes[at]);
            tally[acks ? forge_server(r, forged, p->len)
                : forge_client(r, forged, p->len)]++;
        }
    for (size_t len = 0; len < p->len; len++)
        tally[acks ? forge_server(r, p->bytes, len)
            : forge_client(r, p->bytes, len)]++;
    printf("forge: %zu bytes, %u taken, %u refused, %u changed by a refusal, "
        "%u not opened\n", p->len, tally[0], tally[1], tally[2], tally[3]);
}
