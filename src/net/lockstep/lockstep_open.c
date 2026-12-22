/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "lockstep.h"
#include "replica.h"

static const char *const PARTS[] = { "the streams", "the acks",
    "the datagram", nullptr };

static const char *const STREAMS[] = { "the inputs of a peer",
    "the sums of a peer", nullptr };

static const void *take_stream(lockstep_stream_t *s, uint32_t size,
    uint32_t slots)
{
    s->size = size;
    s->slots = slots;
    s->records = calloc(slots, size);
    return (s->records);
}

static bool take_streams(net_lockstep_t *l, char *why)
{
    uint32_t sums = l->c.window / l->c.check_every + 2;
    lockstep_stream_t *s;
    const void *inputs = nullptr;
    bool taken = true;

    for (uint32_t o = 0; o < l->c.peers && taken; o++) {
        s = lockstep_get_stream(l, o, LOCKSTEP_INPUTS);
        inputs = take_stream(s, l->c.input_bytes, l->c.window);
        taken = replica_room(why, (const void *[]){ inputs, inputs
            ? take_stream(lockstep_get_stream(l, o, LOCKSTEP_SUMS),
            LOCKSTEP_SUM, sums) : inputs }, nullptr, STREAMS);
        s->have = l->c.input_delay;
        for (uint32_t d = 0; d < l->c.peers; d++)
            *lockstep_get_acked(l, d, o, LOCKSTEP_INPUTS) = l->c.input_delay;
    }
    return (taken);
}

static bool take_memory(net_lockstep_t *l, char *why)
{
    uint32_t peers = l->c.peers;

    l->streams = calloc((size_t)peers * LOCKSTEP_STREAMS, sizeof(*l->streams));
    l->acked = calloc((size_t)peers * peers * LOCKSTEP_STREAMS,
        sizeof(*l->acked));
    l->datagram = malloc(l->c.mtu);
    return (replica_room(why, (const void *[]){ l->streams, l->acked,
        l->datagram }, nullptr, PARTS) && take_streams(l, why));
}

net_lockstep_t *net_lockstep_open(const net_lockstep_config_t *c,
    const net_transport_t *t, char *why)
{
    net_lockstep_t *l = nullptr;

    if (!lockstep_check_config(c, why))
        return (nullptr);
    l = calloc(1, sizeof(*l));
    if (l) {
        l->c = *c;
        l->t = *t;
    }
    if (l && take_memory(l, why))
        return (l);
    if (!l)
        snprintf(why, NET_WHY_MOST, "no memory for the lockstep");
    net_lockstep_close(l);
    return (nullptr);
}

void net_lockstep_close(net_lockstep_t *l)
{
    if (!l)
        return;
    for (uint32_t i = 0; l->streams && i < l->c.peers * LOCKSTEP_STREAMS; i++)
        free(l->streams[i].records);
    free(l->streams);
    free(l->acked);
    free(l->datagram);
    free(l);
}
