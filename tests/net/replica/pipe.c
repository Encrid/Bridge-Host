/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rig.h"

static bool lost(pipe_t *p, uint32_t from)
{
    uint32_t *lose = from == PIPE_SERVER ? &p->lose : &p->lose_acks;

    if (!*lose)
        return (false);
    (*lose)--;
    return (true);
}

static void keep_log(pipe_t *p, const end_t *e, uint32_t peer,
    const packet_t *one)
{
    if (e->me == PIPE_SERVER && peer == 0 && p->logged < RIG_LOG)
        p->log[p->logged++] = *one;
    if (e->me == 0)
        p->ack = *one;
}

static int64_t pipe_send(void *ud, uint32_t peer, const void *bytes,
    size_t len)
{
    const end_t *e = ud;
    pipe_t *p = e->p;
    packet_t *one = &p->q[p->n];

    if (p->fail)
        return (-1);
    if (p->n == PIPE_MOST || len > PIPE_BYTES)
        return (0);
    memcpy(one->bytes, bytes, len);
    one->len = len;
    one->from = e->me == PIPE_SERVER ? 0 : e->me;
    one->to = e->me == PIPE_SERVER ? peer : PIPE_SERVER;
    keep_log(p, e, peer, one);
    p->n += !lost(p, e->me);
    return ((int64_t)len);
}

static int64_t pipe_receive(void *ud, uint32_t *peer, void *room,
    size_t len)
{
    const end_t *e = ud;
    pipe_t *p = e->p;
    size_t got = 0;

    if (p->fail == 1)
        return (-1);
    for (uint32_t i = 0; i < p->n; i++) {
        if (p->q[i].to != e->me)
            continue;
        got = p->q[i].len < len ? p->q[i].len : len;
        memcpy(room, p->q[i].bytes, got);
        *peer = p->q[i].from;
        memmove(&p->q[i], &p->q[i + 1], (p->n - i - 1) * sizeof(packet_t));
        p->n--;
        return ((int64_t)got);
    }
    return (0);
}

net_transport_t pipe_end(end_t *e)
{
    return ((net_transport_t){ pipe_send, pipe_receive, e });
}
