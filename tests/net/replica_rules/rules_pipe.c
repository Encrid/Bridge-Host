/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules.h"

static uint32_t swap(pipe_t *p, uint32_t i, uint32_t j)
{
    const packet_t keep = p->q[i];

    p->q[i] = p->q[j];
    p->q[j] = keep;
    return (i != j);
}

void disturb(pipe_t *p, uint64_t *x, uint32_t *reach)
{
    uint32_t i = 0;
    uint32_t j = 0;

    for (uint32_t n = pick(x, 4); n > 0 && p->n > 0; n--) {
        i = pick(x, p->n);
        j = pick(x, p->n);
        if (pick(x, 3) == 0) {
            memmove(&p->q[i], &p->q[i + 1], (p->n - i - 1)
                * sizeof(packet_t));
            p->n--;
            reach[REACH_DROP]++;
        } else if (pick(x, 2) == 0 && p->n < PIPE_MOST) {
            p->q[p->n++] = p->q[i];
            reach[REACH_DUPLICATE]++;
        } else {
            reach[REACH_SWAP] += swap(p, i, j);
        }
    }
}
