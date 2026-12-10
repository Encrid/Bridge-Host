/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "udp.h"

static void give_input(udp_peer_t *p, const udp_plan_t *plan)
{
    uint8_t input[UDP_INPUT];

    if (p->given >= plan->steps)
        return;
    memset(input, (int)(p->me * 31 + p->given), sizeof(input));
    p->given += !net_lockstep_input(p->l, input);
}

static void give_check(udp_peer_t *p)
{
    int result = net_lockstep_check(p->l, p->hash);

    p->check_due = result == 1;
    p->stopped = result < 0;
}

static void take_step(udp_peer_t *p, const udp_plan_t *plan)
{
    uint8_t inputs[NET_PEERS_MOST * UDP_INPUT];
    uint64_t step = 0;
    int result = net_lockstep_step(p->l, &step, inputs);

    p->stopped = result < 0;
    if (result)
        return;
    for (uint32_t i = 0; i < plan->peers * UDP_INPUT; i++)
        p->hash = (p->hash ^ inputs[i]) * 1'099'511'628'211u;
    p->ran++;
    p->check_due = !(step % UDP_CHECK_EVERY);
}

bool udp_turn(udp_peer_t *p, const udp_plan_t *plan)
{
    if (net_lockstep_pump(p->l) || p->stopped)
        return (false);
    give_input(p, plan);
    if (p->check_due)
        give_check(p);
    else if (p->ran < plan->steps)
        take_step(p, plan);
    return (!p->stopped && (p->ran < plan->steps || p->check_due));
}
