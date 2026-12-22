/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "replica.h"

static bool find_input(const net_client_t *c, uint64_t step,
    const void **input)
{
    const uint32_t at = c->history ? (uint32_t)(step % c->history) : 0;

    *input = nullptr;
    if (!c->input_bytes)
        return (true);
    if (c->input_steps[at] != step)
        return (false);
    *input = c->inputs + (size_t)at * c->input_bytes;
    return (true);
}

static int rerun(net_client_t *c, net_chain_t *chain, uint64_t now,
    char *why)
{
    const void *input = nullptr;

    for (uint64_t step = c->at + 1; step <= now; step++) {
        if (!find_input(c, step, &input)) {
            snprintf(why, NET_WHY_MOST, "step %llu: its input is gone",
                (unsigned long long)step);
            return (NET_REFUSED);
        }
        if (c->s.w.run(c->s.w.ud, step, input)
            || net_chain_keep(chain, step)) {
            snprintf(why, NET_WHY_MOST, "step %llu: the run again failed",
                (unsigned long long)step);
            return (NET_REFUSED);
        }
    }
    return (0);
}

static int roll(net_client_t *c, net_chain_t *chain, uint64_t now,
    char *why)
{
    if (!c->s.w.run) {
        snprintf(why, NET_WHY_MOST, "the world lacks run, which a rollback "
            "needs");
        return (NET_REFUSED);
    }
    if (net_chain_restore(chain, c->at)) {
        snprintf(why, NET_WHY_MOST, "the chain cannot restore step %llu",
            (unsigned long long)c->at);
        return (NET_REFUSED);
    }
    memcpy(c->saved, c->places, (size_t)c->s.count * sizeof(place_t));
    if (!client_write(c, why) && !rerun(c, chain, now, why))
        return (0);
    memcpy(c->places, c->saved, (size_t)c->s.count * sizeof(place_t));
    return (NET_REFUSED);
}

int net_client_apply(net_client_t *c, net_chain_t *chain, uint64_t now,
    char *why)
{
    const uint64_t top = c->top;
    const uint64_t last = c->at;
    uint64_t at = now;
    int got = 0;

    c->chained = chain != nullptr;
    if (!top)
        return (!chain && client_moving(c) ? client_write(c, why) : 0);
    if (chain)
        at = top > last ? top : last + 1;
    else
        (void)client_moving(c);
    c->top = 0;
    c->at = at < now ? at : now;
    got = at < now ? roll(c, chain, now, why) : client_write(c, why);
    if (got) {
        c->top = top;
        c->at = last;
    }
    return (got);
}

int net_client_input(net_client_t *c, uint64_t step, const void *input)
{
    const uint32_t at = c->history ? (uint32_t)(step % c->history) : 0;

    if (!c->input_bytes)
        return (NET_REFUSED);
    c->input_steps[at] = step;
    memcpy(c->inputs + (size_t)at * c->input_bytes, input, c->input_bytes);
    return (0);
}
