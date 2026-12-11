/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "reads.h"

int writer_spawn(void *ud, const char *identity, uint64_t *ids,
    uint32_t count)
{
    writer_t *wr = ud;

    wr->spawns++;
    if (wr->fault & WRITE_SPAWN
        || (wr->fault & WRITE_SPAWN_SECOND && wr->spawns == 2))
        return (1);
    ids[0] = 100 + wr->next++;
    printf("spawn %s %u: %llu\n", identity, count,
        (unsigned long long)ids[0]);
    return (0);
}

int writer_spawn_at(void *ud, const uint64_t *ids, uint32_t count)
{
    writer_t *wr = ud;

    printf("spawn at %u ids, from %llu\n", count,
        (unsigned long long)ids[0]);
    return (wr->fault & WRITE_SPAWN ? 1 : 0);
}
