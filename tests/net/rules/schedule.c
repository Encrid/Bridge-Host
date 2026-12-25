/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules.h"

uint64_t priority(const net_candidate_t *c, uint64_t step)
{
    uint64_t age = step > c->last_sent ? step - c->last_sent : 0;

    return ((age > UINT32_MAX ? UINT32_MAX : age) * c->importance);
}

static bool plan_make(rng_t *r, plan_t *p)
{
    bool refused = false;

    p->count = 2 + (uint32_t)rng_below(r, CANDIDATES_MOST - 1);
    p->b = (net_budget_t){ .mtu = 20 + (uint32_t)rng_below(r, 200) };
    refused = rng_below(r, 4) == 0;
    p->b.header = (uint32_t)rng_below(r, p->b.mtu);
    p->b.budget = (uint32_t)rng_below(r, 1000);
    p->b.step = rng_below(r, 4) ? rng_below(r, 100) : (1ULL << 33)
        + rng_below(r, 1ULL << 40);
    if (refused && rng_below(r, 2))
        p->b.mtu = NET_MTU_MOST + 1 + (uint32_t)rng_below(r, 1000);
    else if (refused)
        p->b.header = p->b.mtu + (uint32_t)rng_below(r, 10);
    for (uint32_t i = 0; i < p->count; i++)
        p->in[i] = (net_candidate_t){ .id = rng_below(r, 8),
            .importance = (uint32_t)rng_below(r, 4),
            .last_sent = rng_below(r, p->b.step + 2),
            .bytes = (uint32_t)rng_below(r, p->b.mtu + 10) };
    memcpy(p->out, p->in, sizeof(p->out));
    return (refused);
}

static void reach_plan(const plan_t *p)
{
    const net_candidate_t *o = p->out;

    for (uint32_t i = 0; i < p->count; i++) {
        if (o[i].datagram == NET_HELD)
            reach_hit(R_S_HELD);
        if (o[i].datagram == NET_TOO_LARGE)
            reach_hit(R_S_LARGE);
        if (o[i].datagram >= 1 && o[i].datagram < NET_TOO_LARGE)
            reach_hit(R_S_SECOND);
        if (i && o[i].priority == o[i - 1].priority && o[i].id != o[i - 1].id)
            reach_hit(R_S_TIE);
        if (p->b.step > o[i].last_sent + UINT32_MAX && o[i].importance)
            reach_hit(R_S_CAP);
    }
}

static bool schedule_one(rng_t *r, bool mutant, char *fault, plan_t *p)
{
    bool refused = plan_make(r, p);
    int64_t sent = net_schedule(p->out, p->count, &p->b);
    int64_t want = 0;

    if (refused)
        reach_hit(p->b.mtu > NET_MTU_MOST ? R_S_MTU : R_S_HEADER);
    if (refused)
        return (sent == NET_REFUSED && !memcmp(p->in, p->out, sizeof(p->in))
            ? true : (sprintf(fault, "schedule of mtu %u, header %u: %lld",
            p->b.mtu, p->b.header, (long long)sent), false));
    for (uint32_t i = 0; i < p->count; i++)
        want += p->out[i].datagram < NET_TOO_LARGE;
    if (sent != want)
        return (sprintf(fault, "schedule sent %lld, not %lld", (long long)sent,
            (long long)want), false);
    reach_plan(p);
    return (plan_check(p, mutant, fault));
}

bool rule_schedule(rng_t *r, bool mutant, char *fault)
{
    static plan_t p;

    for (uint32_t t = 0; t < RULES_TRIES / 4; t++) {
        memset(&p, 0, sizeof(p));
        if (!schedule_one(r, mutant, fault, &p))
            return (false);
    }
    return (true);
}
