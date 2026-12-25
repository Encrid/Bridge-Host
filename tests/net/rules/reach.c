/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules.h"

static const char *const REACH_NAMES[R_COUNT] = {
    "tie", "random", "edge", "not-a-number", "bad-scale", "refused", "taken",
    "equal", "changed", "tail", "no-tail", "64-fields",
    "cut", "bit-past-last", "mask-0", "long-varint", "tenth-byte",
    "not-a-number-acked", "float-past-largest",
    "count-0", "count-past-64", "int-size", "float-size", "scale",
    "bytes-0", "kind", "overlap", "past-state", "infinite-scale",
    "mtu-past-largest", "header-fills", "held", "too-large",
    "second-datagram", "tie", "age-cap",
};

static uint32_t *reach_get(void)
{
    static uint32_t counts[R_COUNT];

    return (counts);
}

void reach_hit(uint32_t item)
{
    if (item < R_COUNT)
        reach_get()[item]++;
}

bool reach_claim(const char *rule, uint32_t first, uint32_t end)
{
    uint32_t *counts = reach_get();
    bool all = true;

    for (uint32_t i = first; i < end && i < R_COUNT; i++) {
        printf("reach %s: %s %u\n", rule, REACH_NAMES[i], counts[i]);
        if (!counts[i])
            printf("seed all: %s never reached %s\n", rule, REACH_NAMES[i]);
        all = all && counts[i] > 0;
        counts[i] = 0;
    }
    return (all);
}
