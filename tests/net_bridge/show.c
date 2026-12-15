/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "nb.h"

void nb_sum(nb_t *nb, const net_chain_t *c, uint64_t step)
{
    net_link_t link = {};
    uint64_t sum = 0;

    if (!net_chain_get_link(c, step, &link) && !bridge_checksum(nb->w, &sum))
        printf("sum %llu: %s\n", (unsigned long long)step,
            sum == link.sum ? "equal" : "differs");
}

void nb_link(const net_chain_t *c, uint64_t step)
{
    net_link_t link = {};

    if (net_chain_get_link(c, step, &link))
        printf("link %llu: none\n", (unsigned long long)step);
    else
        printf("link %llu: %s, tick %u\n", (unsigned long long)step,
            link.full ? "full" : "delta", link.tick);
}
