/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "rooms.h"

static bool run_steps(net_lockstep_t *l, uint32_t steps)
{
    uint8_t inputs[8 * 64];
    uint64_t step = 0;
    bool good = true;

    for (uint32_t i = 0; good && i < steps; i++)
        good = !net_lockstep_step(l, &step, inputs) && step == i
            && net_lockstep_check(l, i) != NET_WAIT;
    return (good);
}

static uint32_t count_inputs(net_lockstep_t *l)
{
    static const uint8_t INPUT[64];
    uint32_t taken = 0;

    while (taken < ROOMS_TRIES && !net_lockstep_input(l, INPUT))
        taken++;
    return (taken);
}

static bool is_held(const net_lockstep_config_t *c, uint32_t steps)
{
    const net_transport_t t = rooms_transport();
    const uint64_t most = (uint64_t)c->window - c->input_delay + steps;
    char why[NET_WHY_MOST] = "";
    net_lockstep_t *l = net_lockstep_open(c, &t, why);
    const bool good = l && run_steps(l, steps)
        && count_inputs(l) == (most < ROOMS_TRIES ? most : ROOMS_TRIES);

    net_lockstep_close(l);
    return (good);
}

const char *rooms_window(uint64_t x, bool mutant)
{
    net_lockstep_config_t c;
    uint32_t steps = 0;

    for (uint32_t i = 0; i < ROOMS_TRIALS; i++) {
        c = rooms_draw(&x, i % 2);
        c.check_every = 8;
        steps = (uint32_t)(rooms_next(&x) % (c.input_delay + 1));
        rooms_get()->reach[i % 2]++;
        if (is_held(&c, steps) == mutant)
            return ("a peer takes other inputs than its window holds");
    }
    return (nullptr);
}
