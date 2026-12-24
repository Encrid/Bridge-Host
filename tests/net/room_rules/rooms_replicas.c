/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <stdio.h>
#include <string.h>

#include "rooms.h"

static void draw_type(drawn_t *d, uint32_t t, uint32_t size)
{
    memset(d->names[t], 't', size);
    d->names[t][size] = 0;
    d->fields[t] = (net_field_t){ 1.0, 0, size, NET_FIELD_BYTES,
        NET_BLEND_NONE, {} };
    d->types[t] = (net_type_t){ d->names[t], { &d->fields[t], 1, size } };
}

static net_replica_config_t draw_shape(uint64_t *x, drawn_t *d)
{
    const uint32_t types = 1 + (uint32_t)(rooms_next(x) % ROOMS_TYPES);
    const uint32_t kept = (uint32_t)(rooms_next(x) % NET_BASELINES_MOST);
    const uint32_t shift = (uint32_t)(rooms_next(x) % 32);

    for (uint32_t t = 1; t < types; t++)
        draw_type(d, t, 1 + (uint32_t)(rooms_next(x) % ROOMS_SIZE));
    draw_type(d, 0, 4);
    d->fields[0].kind = NET_FIELD_FLOAT;
    d->fields[0].blend = NET_BLEND_LINEAR;
    return ((net_replica_config_t){ d->types, types, 1,
        (UINT32_MAX - 1) >> shift, kept + 1 + !kept, NET_MTU_MOST, 0 });
}

static void draw(uint64_t *x, drawn_t *d)
{
    const net_replica_config_t shape = draw_shape(x, d);

    d->serves = rooms_next(x) & 1;
    d->server = (net_server_config_t){ .replica = shape,
        .clients = 1 + (uint32_t)(rooms_next(x) % NET_PEERS_MOST),
        .budget = NET_MTU_MOST, .importance = 1,
        .tables = (uint32_t)rooms_next(x) | 1,
        .changes = (uint32_t)rooms_next(x) | 1 };
    d->client = (net_client_config_t){ .replica = shape, .identity = "a:b",
        .blend = 0.5 * (double)(rooms_next(x) & 1),
        .history = (uint32_t)(rooms_next(x) % 100) };
    if (d->client.history)
        d->client.input_bytes = (uint32_t)rooms_next(x) | 1;
}

static bool open_one(drawn_t *d, uint64_t memory, char *why)
{
    const net_world_t w = rooms_world();
    const net_transport_t t = rooms_transport();
    net_server_t *s = nullptr;
    net_client_t *c = nullptr;

    d->server.memory = memory;
    d->client.memory = memory;
    rooms_get()->asked = 0;
    if (d->serves)
        s = net_server_open(&d->server, &w, &t, why);
    else
        c = net_client_open(&d->client, &w, &t, why);
    net_server_close(s);
    net_client_close(c);
    return (s || c);
}

const char *rooms_replicas(uint64_t x, bool mutant)
{
    static drawn_t d;
    char why[NET_WHY_MOST] = "";
    unsigned long long stated = 0;
    const char *take = nullptr;

    for (uint32_t i = 0; i < ROOMS_TRIALS; i++) {
        draw(&x, &d);
        rooms_get()->reach[(uint64_t)d.client.replica.count
            * d.client.replica.baselines > UINT32_MAX]++;
        take = open_one(&d, 1, why) ? nullptr : strstr(why, " take ");
        if (!take || sscanf(take, " take %llu bytes", &stated) != 1)
            return ("an open past its memory does not state its bytes");
        if (!open_one(&d, UINT64_MAX, why))
            return ("an open inside its memory is refused");
        if ((rooms_get()->asked == stated) == mutant)
            return ("an open takes other bytes than it states");
    }
    return (nullptr);
}
