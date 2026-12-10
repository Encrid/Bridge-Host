/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "lockstep.h"

static bool check_counts(const net_lockstep_config_t *c, char *why)
{
    if (c->peers < 2 || c->peers > NET_PEERS_MOST)
        snprintf(why, NET_WHY_MOST, "peers is %u: from 2 to %u", c->peers,
            NET_PEERS_MOST);
    else if (c->me >= c->peers)
        snprintf(why, NET_WHY_MOST, "me is %u, and the last peer is %u",
            c->me, c->peers - 1);
    else
        return (true);
    return (false);
}

static bool check_steps(const net_lockstep_config_t *c, char *why)
{
    if (!c->input_bytes)
        snprintf(why, NET_WHY_MOST, "input_bytes is 0: from 1");
    else if (c->window <= c->input_delay)
        snprintf(why, NET_WHY_MOST, "window is %u, and it must be above "
            "input_delay, %u", c->window, c->input_delay);
    else
        return (true);
    return (false);
}

static bool check_topology(const net_lockstep_config_t *c, char *why)
{
    if (c->topology != NET_MESH && c->topology != NET_RELAY)
        snprintf(why, NET_WHY_MOST, "topology is %u: NET_MESH or NET_RELAY",
            c->topology);
    else if (c->topology == NET_RELAY && c->relay >= c->peers)
        snprintf(why, NET_WHY_MOST, "relay is %u, and the last peer is %u",
            c->relay, c->peers - 1);
    else
        return (true);
    return (false);
}

static bool check_mtu(const net_lockstep_config_t *c, char *why)
{
    uint64_t need = (uint64_t)LOCKSTEP_HEAD + LOCKSTEP_BLOCKS
        + (uint64_t)(c->peers - 1) * LOCKSTEP_ACK + LOCKSTEP_BLOCK
        + (c->input_bytes > LOCKSTEP_SUM ? c->input_bytes : LOCKSTEP_SUM);

    if (!c->check_every)
        snprintf(why, NET_WHY_MOST, "check_every is 0: from 1");
    else if (c->mtu < need || c->mtu > NET_MTU_MOST)
        snprintf(why, NET_WHY_MOST, "mtu is %u: from %llu, for %u peers with "
            "inputs of %u bytes, to %u", c->mtu, (unsigned long long)need,
            c->peers, c->input_bytes, NET_MTU_MOST);
    else
        return (true);
    return (false);
}

bool lockstep_check_config(const net_lockstep_config_t *c, char *why)
{
    return (check_counts(c, why) && check_steps(c, why)
        && check_topology(c, why) && check_mtu(c, why));
}
