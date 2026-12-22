/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "rig.h"

static bool held(rig_t *r, uint32_t first, unsigned long n)
{
    for (unsigned long i = 0; i < n; i++)
        if (fake_at(&r->world, first + (uint32_t)i)) {
            printf("spawns: index %lu is held already\n", first + i);
            return (true);
        }
    return (false);
}

static bool refused(rig_t *r, uint32_t first, unsigned long n)
{
    const uint32_t have = r->world.s.n;

    if (n > FAKE_MOST - have) {
        printf("spawns: %lu entities and %u held are past the most, %u\n",
            n, have, FAKE_MOST);
        return (true);
    }
    if (n > RIG_INDICES || first > RIG_INDICES - n) {
        printf("spawns: indices %u to %lu are past the indices, %u\n",
            first, first + n - 1, RIG_INDICES);
        return (true);
    }
    return (held(r, first, n));
}

bool rig_spawns(rig_t *r, uint32_t first, const char *count)
{
    char word[48];
    const unsigned long n = strtoul(count, nullptr, 10);

    if (refused(r, first, n))
        return (true);
    for (unsigned long i = 0; i < n; i++) {
        snprintf(word, sizeof(word), "spawn:%lu:5", first + i);
        (void)rig_op(r, word);
    }
    return (true);
}
