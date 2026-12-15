/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "chain.h"

static bool find_full(const net_chain_t *c, uint64_t step, uint64_t *at)
{
    *at = step;
    while (*at > c->first && !chain_get_slot(c, *at)->link.full)
        (*at)--;
    return (chain_get_slot(c, *at)->link.full);
}

int net_chain_restore(net_chain_t *c, uint64_t step)
{
    const net_link_t *l = nullptr;
    uint64_t at = 0;

    if (!chain_holds(c, step) || !find_full(c, step, &at))
        return (NET_REFUSED);
    for (; at <= step; at++) {
        l = &chain_get_slot(c, at)->link;
        if (c->w.apply(c->w.ud, l->at, l->bytes))
            return (NET_REFUSED);
    }
    c->count = step - c->first + 1;
    return (0);
}

int net_chain_get_link(const net_chain_t *c, uint64_t step, net_link_t *link)
{
    if (!chain_holds(c, step))
        return (NET_REFUSED);
    *link = chain_get_slot(c, step)->link;
    return (0);
}
