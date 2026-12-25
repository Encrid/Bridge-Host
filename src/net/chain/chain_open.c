/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "chain.h"

static bool check_config(const net_chain_config_t *c, const net_world_t *w,
    char *why)
{
    const int calls = (w->read_tick != nullptr) + (w->take_image != nullptr)
        + (w->take_delta != nullptr) + (w->checksum != nullptr)
        + (w->apply != nullptr);

    if (calls != 5) {
        snprintf(why, NET_WHY_MOST, "the world lacks a call of the chain");
        return (false);
    }
    if (!c->keyframe || !c->history || c->history > NET_HISTORY_MOST) {
        snprintf(why, NET_WHY_MOST, "keyframe is %u and history is %u: each "
            "from 1, and history at most %u", c->keyframe, c->history,
            NET_HISTORY_MOST);
        return (false);
    }
    return (true);
}

net_chain_t *net_chain_open(const net_chain_config_t *c,
    const net_world_t *w, char *why)
{
    net_chain_t *chain = nullptr;

    if (!check_config(c, w, why))
        return (nullptr);
    chain = calloc(1, sizeof(*chain));
    if (chain)
        *chain = (net_chain_t){ *w, calloc(c->history, sizeof(chain_slot_t)),
            c->keyframe, c->history, 0, 0 };
    if (chain && chain->slots)
        return (chain);
    snprintf(why, NET_WHY_MOST, "no memory for %s", chain ? "the links"
        : "the chain");
    net_chain_close(chain);
    return (nullptr);
}

void net_chain_close(net_chain_t *c)
{
    if (!c)
        return;
    for (uint32_t i = 0; c->slots && i < c->history; i++)
        free(c->slots[i].room);
    free(c->slots);
    free(c);
}

chain_slot_t *chain_get_slot(const net_chain_t *c, uint64_t step)
{
    return (&c->slots[step % c->history]);
}

bool chain_holds(const net_chain_t *c, uint64_t step)
{
    return (step >= c->first && step - c->first < c->count);
}
