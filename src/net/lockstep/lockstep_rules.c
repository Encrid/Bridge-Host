/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "lockstep.h"

lockstep_stream_t *lockstep_get_stream(const net_lockstep_t *l,
    uint32_t origin, uint32_t stream)
{
    return (&l->streams[origin * LOCKSTEP_STREAMS + stream]);
}

uint32_t *lockstep_get_acked(const net_lockstep_t *l, uint32_t dest,
    uint32_t origin, uint32_t stream)
{
    uint32_t peers = l->c.peers;

    return (&l->acked[(dest * peers + origin) * LOCKSTEP_STREAMS + stream]);
}

bool lockstep_is_forwarded(const net_lockstep_config_t *c, uint32_t sender,
    uint32_t origin, uint32_t receiver)
{
    if (receiver == sender || receiver == origin)
        return (false);
    if (c->topology == NET_MESH || sender != c->relay)
        return (origin == sender
            && (c->topology == NET_MESH || receiver == c->relay));
    return (true);
}

bool lockstep_is_talking(const net_lockstep_config_t *c, uint32_t peer)
{
    if (peer == c->me)
        return (false);
    return (c->topology == NET_MESH || c->me == c->relay || peer == c->relay);
}

uint32_t lockstep_count_acks(const net_lockstep_config_t *c, uint32_t sender,
    uint32_t receiver)
{
    uint32_t count = 0;

    for (uint32_t o = 0; o < c->peers; o++)
        count += lockstep_is_forwarded(c, sender, o, receiver);
    return (count);
}
