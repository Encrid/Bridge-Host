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

const uint8_t *client_blend(const net_client_t *c, uint32_t i)
{
    const uint32_t b = c->s.baselines;
    const place_t *p = &c->places[i];
    uint8_t *ring = client_ring(c, i);
    const uint8_t *newest = shape_kept(&c->s, ring, (p->next + b - 1) % b);
    const uint8_t *older = nullptr;
    uint8_t *out = nullptr;

    if (c->blend <= 0.0)
        return (newest + sizeof(uint64_t));
    older = shape_kept(&c->s, ring, (p->next + b - 2) % b);
    if (!get_u64(older))
        return (newest + sizeof(uint64_t));
    out = c->blended + (size_t)i * c->s.record;
    memcpy(out, newest + sizeof(uint64_t), c->s.record);
    for (uint32_t t = 0; t < c->s.types; t++)
        replica_blend_layout(&c->s.kinds[t].layout, out + c->s.kinds[t].at,
            older + sizeof(uint64_t) + c->s.kinds[t].at, c->blend);
    return (out);
}
