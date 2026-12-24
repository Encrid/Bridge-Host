/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "rooms.h"

net_lockstep_config_t rooms_draw(uint64_t *x, bool wide)
{
    net_lockstep_config_t c = { .peers = 2 + (uint32_t)(rooms_next(x) % 7),
        .input_bytes = 1 + (uint32_t)(rooms_next(x) % 64),
        .input_delay = 1 + (uint32_t)(rooms_next(x) % 16),
        .mtu = NET_MTU_MOST, .topology = NET_MESH };

    c.window = wide ? UINT32_MAX : c.input_delay + ROOMS_TRIES;
    c.window -= (uint32_t)(rooms_next(x) % (wide ? 4 : ROOMS_TRIES));
    return (c);
}

static uint64_t ask(const net_lockstep_config_t *c)
{
    const net_transport_t t = rooms_transport();
    char why[NET_WHY_MOST] = "";
    net_lockstep_t *l = nullptr;

    rooms_get()->asked = 0;
    l = net_lockstep_open(c, &t, why);
    net_lockstep_close(l);
    return (l ? rooms_get()->asked : 0);
}

static uint64_t count_bytes(const net_lockstep_config_t *c)
{
    uint64_t sums = (uint64_t)c->window / c->check_every + 2;

    sums = sums > UINT32_MAX ? UINT32_MAX : sums;
    return (c->peers * ((uint64_t)c->window * c->input_bytes + sums * 8));
}

const char *rooms_streams(uint64_t x, bool mutant)
{
    net_lockstep_config_t c;
    net_lockstep_config_t least;
    bool wide = false;

    for (uint32_t i = 0; i < ROOMS_TRIALS; i++) {
        wide = i % 2;
        c = rooms_draw(&x, wide);
        c.check_every = i % 4 < 2 ? 1 : 1 + (uint32_t)rooms_next(&x) % 99;
        least = c;
        least.window = c.input_delay + 1;
        rooms_get()->reach[wide]++;
        if ((ask(&c) - ask(&least) == count_bytes(&c) - count_bytes(&least))
            == mutant)
            return ("a lockstep takes other bytes than its window needs");
    }
    return (nullptr);
}
