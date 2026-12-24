/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

bool client_check_blend(const net_client_config_t *c, char *why)
{
    if (!(c->blend >= 0.0 && c->blend < 1.0))
        return (replica_say(why, "blend is %g: from 0 to below 1",
            c->blend));
    if (c->blend > 0.0 && c->replica.baselines == 1)
        return (replica_say(why, "blend is %g and baselines is %u: a blend "
            "needs 2 baselines", c->blend, c->replica.baselines));
    return (true);
}

bool client_shape(net_client_t *n, const net_client_config_t *c,
    const net_world_t *w, char *why)
{
    const double blend = c->blend;
    uint32_t marked = 0;

    if (!shape_open(&n->s, &c->replica, w, why))
        return (false);
    for (uint32_t t = 0; t < n->s.types; t++)
        for (uint32_t f = 0; f < n->s.kinds[t].layout.count; f++)
            marked += n->s.kinds[t].layout.fields[f].blend != 0;
    if (blend > 0.0 && !marked)
        return (replica_say(why, "blend is %g and no field has a blend: mark "
            "the positions and the rotations", blend));
    return (true);
}

static const uint8_t *newest_of(const net_client_t *c, uint32_t i)
{
    const uint32_t b = c->s.baselines;

    return (shape_kept(&c->s, client_ring(c, i), (c->places[i].next + b - 1)
        % b) + sizeof(uint64_t));
}

const uint8_t *client_blend(net_client_t *c, uint32_t i)
{
    const uint8_t *newest = newest_of(c, i);
    uint8_t *shown = nullptr;
    uint8_t *next = nullptr;

    if (c->blend <= 0.0 || c->chained)
        return (newest);
    shown = c->blended + (size_t)i * 2 * c->s.record;
    next = shown + c->s.record;
    if (c->places[i].shown == SHOWN_NONE)
        memcpy(shown, newest, c->s.record);
    memcpy(next, shown, c->s.record);
    for (uint32_t t = 0; t < c->s.types; t++)
        (void)replica_blend_step(&c->s.kinds[t].layout, next
            + c->s.kinds[t].at, newest + c->s.kinds[t].at, c->blend);
#ifdef NET_CUT_KEEP_EARLY
    client_blend_keep(c, i);
#endif
    return (next);
}

void client_blend_keep(net_client_t *c, uint32_t i)
{
    uint8_t *shown = nullptr;

    if (c->blend <= 0.0 || c->chained)
        return;
    shown = c->blended + (size_t)i * 2 * c->s.record;
    memcpy(shown, shown + c->s.record, c->s.record);
    c->places[i].shown = memcmp(shown, newest_of(c, i), c->s.record)
        ? SHOWN_MOVING : SHOWN_SETTLED;
}
