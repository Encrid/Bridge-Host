/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "nb.h"

static int apply(void *ud, const void *at, uint64_t len)
{
    return (bridge_apply_image(((nb_t *)ud)->w, at, len));
}

static int seed(void *ud, const void *at, uint64_t len)
{
    return (bridge_seed_image(((nb_t *)ud)->w, at, len));
}

net_world_t nb_world(nb_t *nb)
{
    net_world_t w = nb_calls();

    w.apply = apply;
    w.seed = seed;
    w.load = nb_load;
    w.ud = nb;
    return (w);
}

void nb_join(const nb_t *nb, const net_chain_t *c, uint64_t step)
{
    nb_t other = *nb;
    net_world_t w = {};
    net_link_t link = {};
    uint64_t sum = 0;
    char why[NET_WHY_MOST] = "";

    if (net_chain_get_link(c, step, &link) || !nb_open(&other, false))
        return;
    w = nb_world(&other);
    if (net_join(&w, link.at, link.bytes, why))
        printf("join %llu: refused: %s\n", (unsigned long long)step, why);
    else if (!bridge_checksum(other.w, &sum))
        printf("join %llu: 0, sum %s\n", (unsigned long long)step,
            sum == link.sum ? "equal" : "differs");
    (void)bridge_destroy(other.w);
}

void nb_apply(nb_t *nb, const net_chain_t *c, uint64_t step)
{
    net_link_t link = {};

    if (!net_chain_get_link(c, step, &link))
        printf("apply %llu: %d\n", (unsigned long long)step,
            apply(nb, link.at, link.bytes));
}
