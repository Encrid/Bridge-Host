/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "lockstep.h"

static int receive_all(net_lockstep_t *l)
{
    uint32_t from = 0;
    int64_t got = 1;

    for (uint32_t i = 0; i < LOCKSTEP_RECEIVE_MOST && got > 0; i++) {
        got = l->t.receive(l->t.ud, &from, l->datagram, l->c.mtu);
        if (got > 0)
            lockstep_receive(l, from, l->datagram, (size_t)got);
    }
    return (got < 0 ? -1 : 0);
}

int net_lockstep_pump(net_lockstep_t *l)
{
    int result = receive_all(l);

    for (uint32_t d = 0; d < l->c.peers; d++)
        if (lockstep_is_talking(&l->c, d) && lockstep_send(l, d))
            result = -1;
    l->rounds++;
    return (result);
}

int net_lockstep_get_desync(const net_lockstep_t *l, net_desync_t *d)
{
    if (!l->desynced)
        return (0);
    *d = l->desync;
    return (1);
}

void net_lockstep_get_counts(const net_lockstep_t *l, net_counts_t *c)
{
    *c = l->counts;
}
