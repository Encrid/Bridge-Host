/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rig.h"

static void settle(rig_t *r)
{
    r->sc.relevant = r->norel ? nullptr : r->sc.relevant;
    r->sc.replica.types = r->nocall == 4 ? nullptr : r->sc.replica.types;
    r->sc.memory = r->memory;
    r->fields[2].kind = r->bytes ? NET_FIELD_BYTES : r->fields[2].kind;
    if (r->wide)
        r->fields[0] = (net_field_t){ .scale = 100.0, .size = sizeof(double),
            .kind = NET_FIELD_FLOAT };
    if (r->rot)
        r->fields[0] = (net_field_t){ .scale = 100.0, .size = sizeof(float),
            .kind = NET_FIELD_FLOAT };
    r->fields[0].blend = (uint8_t)(r->marks & 3);
    r->fields[1].blend = (uint8_t)(r->marks >> 2 & 3);
    r->types[0].layout.count = r->wide ? 1 : r->types[0].layout.count;
    r->cc.replica = r->sc.replica;
    r->cc.memory = r->cmemory;
    r->cc.start = r->start;
}

static bool open_client(rig_t *r, uint32_t c)
{
    char why[NET_WHY_MOST] = "";
    net_world_t w = fake_world(&r->worlds[c]);
    net_transport_t t = {};

    w.write = r->nocall == 2 ? nullptr : w.write;
    w.run = r->nocall == 3 ? nullptr : w.run;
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

static bool open_server(rig_t *r)
{
    char why[NET_WHY_MOST] = "";
    net_world_t w = fake_world(&r->world);
    net_transport_t t = {};

    w.read_tick = r->nocall == 1 ? nullptr : w.read_tick;
    r->ends[RIG_CLIENTS] = (end_t){ &r->pipe, PIPE_SERVER, 0 };
    t = pipe_end(&r->ends[RIG_CLIENTS]);
    r->server = net_server_open(&r->sc, &w, &t, why);
    if (!r->server)
        printf("server: %s\n", why);
    return (r->server != nullptr);
}

bool rig_open(rig_t *r)
{
    settle(r);
    if (r->nocall != 5 && !open_server(r))
        return (false);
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
