/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "replica.h"

static bool check_numbers(const net_replica_config_t *c, char *why)
{
    if (!c->types || !c->type_count || c->type_count > NET_TYPES_MOST)
        return (replica_say(why, "type_count is %u: from 1 to %u, with types",
            c->type_count, NET_TYPES_MOST));
    if (!c->first || !c->count || c->count > UINT32_MAX - c->first)
        return (replica_say(why, "the range is %u entities from index %u: "
            "from index 1, and below index %u", c->count, c->first,
            UINT32_MAX));
    if (!c->baselines || c->baselines > NET_BASELINES_MOST)
        return (replica_say(why, "baselines is %u: from 1 to %u",
            c->baselines, NET_BASELINES_MOST));
    if (c->mtu > NET_MTU_MOST)
        return (replica_say(why, "mtu is %u: at most %u", c->mtu,
            NET_MTU_MOST));
    return (true);
}

bool shape_open(shape_t *s, const net_replica_config_t *c,
    const net_world_t *w, char *why)
{
    s->w = *w;
    if (!check_numbers(c, why) || !shape_types(s, c, why))
        return (false);
    s->first = c->first;
    s->count = c->count;
    s->baselines = c->baselines;
    s->mtu = c->mtu;
    if (s->mtu >= STATE_HEADER + s->entry_most)
        return (true);
    return (replica_say(why, "mtu is %u: the largest entry needs %llu bytes",
        s->mtu, (unsigned long long)(STATE_HEADER + s->entry_most)));
}

void shape_close(shape_t *s)
{
    free(s->zeros);
    free(s->datagram);
    free(s->scratch);
    free(s->entry);
}

uint8_t *shape_kept(const shape_t *s, uint8_t *ring, uint32_t k)
{
    return (ring + (size_t)k * (sizeof(uint64_t) + s->record));
}

bool shape_slot(const shape_t *s, uint64_t id, uint32_t *slot)
{
    const uint32_t index = (uint32_t)id;
    const uint32_t generation = (uint32_t)(id >> 32);

    if (index < s->first || index - s->first >= s->count || !generation
        || generation == UINT32_MAX)
        return (false);
    *slot = index - s->first;
    return (true);
}
