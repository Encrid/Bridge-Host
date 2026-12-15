/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "chain_test.h"

void chain_test_keep(net_chain_t *c, const fake_t *f, uint64_t step)
{
    const int got = net_chain_keep(c, step);

    printf("keep %llu: %d, since %u\n", (unsigned long long)step, got,
        f->since);
}

void chain_test_restore(net_chain_t *c, const fake_t *f, uint64_t step)
{
    const int got = net_chain_restore(c, step);

    printf("restore %llu: %d, state %llu, tick %lld\n",
        (unsigned long long)step, got, (unsigned long long)f->state,
        (long long)f->tick);
}

void chain_test_link(const net_chain_t *c, uint64_t step)
{
    net_link_t link = {};

    if (net_chain_get_link(c, step, &link)) {
        printf("link %llu: none\n", (unsigned long long)step);
        return;
    }
    printf("link %llu: %s, %llu bytes, tick %u, sum %llu\n",
        (unsigned long long)link.step, link.full ? "full" : "delta",
        (unsigned long long)link.bytes, link.tick,
        (unsigned long long)link.sum);
}
