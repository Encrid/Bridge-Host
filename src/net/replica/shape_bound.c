/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "replica.h"
#include "room.h"

static const char *const PARTS[] = { "the zero record", "the datagram",
    "the scratch record", "the entry", nullptr };

bool shape_bound(wide_t bytes, const shape_t *s, uint32_t clients,
    char *why)
{
    const uint64_t most = s->memory ? s->memory : NET_REPLICA_MEMORY_DEFAULT;
    char who[48] = "";

    if (bytes <= most)
        return (true);
    if (clients)
        snprintf(who, sizeof(who), "%u clients, ", clients);
    return (replica_say(why, "memory: %s%u entities and a record of %u "
        "bytes take %llu bytes, past %llu", who, s->count, s->record,
        (unsigned long long)(bytes > UINT64_MAX ? UINT64_MAX
        : (uint64_t)bytes), (unsigned long long)most));
}

bool shape_room(shape_t *s, char *why)
{
    s->zeros = calloc(1, s->record);
    s->datagram = calloc(1, s->mtu);
    s->scratch = calloc(1, s->record);
    s->entry = calloc(1, s->mtu);
    return (net_room(why, (const void *[]){ s->zeros, s->datagram,
        s->scratch, s->entry }, nullptr, PARTS));
}

bool ring_find(const shape_t *s, uint8_t *ring, uint64_t step, uint32_t *k)
{
    for (uint32_t i = 0; i < s->baselines; i++)
        if (get_u64(shape_kept(s, ring, i)) == step) {
            *k = i;
            return (true);
        }
    return (false);
}

uint8_t *ring_push(const shape_t *s, uint8_t *ring, uint32_t *next,
    uint64_t step)
{
    uint8_t *kept = shape_kept(s, ring, *next);

    put_u64(kept, step);
    *next = (*next + 1) % s->baselines;
    return (kept + sizeof(uint64_t));
}

void ring_clear(const shape_t *s, uint8_t *ring, uint32_t *next)
{
    memset(ring, 0, (size_t)s->baselines * (sizeof(uint64_t) + s->record));
    *next = 0;
}
