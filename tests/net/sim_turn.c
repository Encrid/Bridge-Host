/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "sim.h"

static void give_input(sim_peer_t *p, const sim_plan_t *plan)
{
    uint8_t input[SIM_INPUT];

    if (p->given >= plan->steps)
        return;
    memset(input, (int)(p->end.me * 31 + p->given), sizeof(input));
    p->given += !net_lockstep_input(p->l, input);
}

static void fold(sim_peer_t *p, const uint8_t *inputs, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
        p->hash = (p->hash ^ inputs[i]) * 1'099'511'628'211u;
}

static void give_check(sim_peer_t *p, const sim_plan_t *plan)
{
    uint64_t sum = p->hash;
    int result;

    if (p->end.me == plan->bad_peer && p->ran > plan->bad_step)
        sum++;
    result = net_lockstep_check(p->l, sum);
    p->check_due = result == 1;
    p->stopped = result < 0;
}

static void take_step(sim_peer_t *p, const sim_plan_t *plan)
{
    uint8_t inputs[NET_PEERS_MOST * SIM_INPUT];
    uint64_t step = 0;
    int result = net_lockstep_step(p->l, &step, inputs);

    p->stopped = result < 0;
    if (result)
        return;
    fold(p, inputs, plan->peers * SIM_INPUT);
    if (!p->seen && inputs[SIM_INPUT])
        p->seen = step + 1;
    p->ran++;
    p->check_due = !(step % SIM_CHECK_EVERY);
}

bool sim_turn(sim_peer_t *p, const sim_plan_t *plan)
{
    if (net_lockstep_pump(p->l) || p->stopped)
        return (false);
    give_input(p, plan);
    if (p->check_due)
        give_check(p, plan);
    else if (p->ran < plan->steps)
        take_step(p, plan);
    return (!p->stopped && (p->ran < plan->steps || p->check_due));
}
