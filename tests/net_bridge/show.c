/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        printf("link %llu: %s, tick %u\nlink %llu: %llu bytes\n",
            (unsigned long long)step, link.full ? "full" : "delta", link.tick,
            (unsigned long long)step, (unsigned long long)link.bytes);
}

void nb_flip(nb_t *nb, const net_chain_t *c, uint64_t step, uint64_t at)
{
    net_link_t link = {};
    uint8_t *copy = nullptr;
    uint64_t sum = 0;
    uint64_t after = 0;

    if (net_chain_get_link(c, step, &link) || at >= link.bytes)
        return;
    copy = malloc(link.bytes);
    if (copy && !bridge_checksum(nb->w, &sum)) {
        memcpy(copy, link.at, link.bytes);
        copy[at] ^= 0x01;
        printf("flip %llu: %d\n", (unsigned long long)step,
            bridge_apply_image(nb->w, copy, link.bytes));
        if (!bridge_checksum(nb->w, &after))
            printf("world: %s\n", after == sum ? "unchanged" : "changed");
    }
    free(copy);
}
