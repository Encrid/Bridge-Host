/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rig.h"

static bool open_client(rig_t *r, uint32_t c)
{
    char why[NET_WHY_MOST] = "";
    net_world_t w = fake_world(&r->worlds[c]);
    net_transport_t t = {};

    w.write = r->nocall == 2 ? nullptr : w.write;
    w.run = r->nocall == 3 ? nullptr : w.run;
    r->cc.replica = r->sc.replica;
    r->cc.memory = r->cmemory;
    r->ends[c] = (end_t){ &r->pipe, c, 0 };
    t = pipe_end(&r->ends[c]);
    r->clients[c] = net_client_open(&r->cc, &w, &t, why);
    if (!r->clients[c]) {
        printf("client %u: %s\n", c, why);
        return (false);
    }
    if (r->chain.keyframe)
        r->chains[c] = net_chain_open(&r->chain, &w, why);
    if (r->chain.keyframe && !r->chains[c])
        printf("chain %u: %s\n", c, why);
    return (!r->chain.keyframe || r->chains[c]);
}

bool rig_open(rig_t *r)
{
    char why[NET_WHY_MOST] = "";
    net_world_t w = fake_world(&r->world);
    net_transport_t t = {};

    w.read_tick = r->nocall == 1 ? nullptr : w.read_tick;
    r->sc.relevant = r->norel ? nullptr : r->sc.relevant;
    r->sc.replica.types = r->nocall == 4 ? nullptr : r->sc.replica.types;
    r->ends[RIG_CLIENTS] = (end_t){ &r->pipe, PIPE_SERVER, 0 };
    t = pipe_end(&r->ends[RIG_CLIENTS]);
    r->sc.memory = r->memory;
    r->server = net_server_open(&r->sc, &w, &t, why);
    if (!r->server) {
        printf("server: %s\n", why);
        return (false);
    }
    for (uint32_t c = 0; c < r->sc.clients && c < RIG_CLIENTS; c++)
        if (!open_client(r, c))
            return (false);
    printf("open\n");
    return (true);
}

void rig_close(rig_t *r)
{
    net_server_close(r->server);
    for (uint32_t c = 0; c < RIG_CLIENTS; c++) {
        net_client_close(r->clients[c]);
        net_chain_close(r->chains[c]);
    }
}
