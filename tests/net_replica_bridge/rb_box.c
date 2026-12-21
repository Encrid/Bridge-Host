/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rb.h"

static int64_t box_send(void *ud, [[maybe_unused]] uint32_t peer,
    const void *bytes, size_t len)
{
    const rb_end_t *e = ud;

    if (e->out->n == RB_BOX || len > RB_BYTES)
        return (0);
    memcpy(e->out->notes[e->out->n].bytes, bytes, len);
    e->out->notes[e->out->n++].len = len;
    return ((int64_t)len);
}

static int64_t box_receive(void *ud, uint32_t *peer, void *room, size_t len)
{
    const rb_end_t *e = ud;
    const size_t got = e->in->n ? e->in->notes[0].len : 0;

    if (!e->in->n || got > len)
        return (0);
    memcpy(room, e->in->notes[0].bytes, got);
    *peer = 0;
    memmove(&e->in->notes[0], &e->in->notes[1],
        (e->in->n - 1) * sizeof(rb_note_t));
    e->in->n--;
    return ((int64_t)got);
}

net_transport_t rb_end(rb_end_t *e)
{
    return ((net_transport_t){ box_send, box_receive, e });
}

static bool open_net(rb_t *rb, const net_server_config_t *sc,
    const net_client_config_t *cc)
{
    char why[NET_WHY_MOST] = "";
    const net_world_t sw = rb_calls(rb->server.w);
    const net_world_t cw = rb_calls(rb->client.w);
    const net_transport_t st = rb_end(&rb->ends[0]);
    const net_transport_t ct = rb_end(&rb->ends[1]);
    const net_chain_config_t chain = { 1, 16 };

    rb->s = net_server_open(sc, &sw, &st, why);
    if (rb->s)
        rb->c = net_client_open(cc, &cw, &ct, why);
    if (rb->c && rb->predict)
        rb->chain = net_chain_open(&chain, &cw, why);
    if (!rb->s || !rb->c || (rb->predict && !rb->chain))
        printf("open: %s\n", why);
    return (rb->s && rb->c && (!rb->predict || rb->chain));
}

bool rb_open(rb_t *rb)
{
    net_server_config_t sc = {};
    net_client_config_t cc = { .identity = rb->grant ? RB_LOOK
        : RB_MODULE };

    if (!rb_open_world(rb, &rb->server, "net:ngrow")
        || !rb_open_world(rb, &rb->client, nullptr))
        return (false);
    rb->field = (net_field_t){ .size = 4, .kind = NET_FIELD_INT };
    rb->type = (net_type_t){ "net:grow_t", { &rb->field, 1, 4 } };
    rb->ends[0] = (rb_end_t){ &rb->to_server, &rb->to_client };
    rb->ends[1] = (rb_end_t){ &rb->to_client, &rb->to_server };
    sc = (net_server_config_t){ .clients = 1, .budget = 4800,
        .importance = 1, .tables = RB_TABLES, .changes = 256 };
    sc.replica = (net_replica_config_t){ &rb->type, 1, rb->first, RB_COUNT,
        4, 1200, 0 };
    cc.replica = sc.replica;
    return (open_net(rb, &sc, &cc));
}
