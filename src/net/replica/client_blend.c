/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

static double mix(double newest, double older, double blend)
{
    return (newest + blend * (older - newest));
}

static void blend_field(const net_field_t *f, uint8_t *out,
    const uint8_t *older, double blend)
{
    float narrow[2] = {};
    double wide[2] = {};

    if (f->kind != NET_FIELD_FLOAT)
        return;
    if (f->size == sizeof(float)) {
        memcpy(&narrow[0], out + f->offset, sizeof(float));
        memcpy(&narrow[1], older + f->offset, sizeof(float));
        narrow[0] = (float)mix(narrow[0], narrow[1], blend);
        memcpy(out + f->offset, &narrow[0], sizeof(float));
        return;
    }
    memcpy(&wide[0], out + f->offset, sizeof(double));
    memcpy(&wide[1], older + f->offset, sizeof(double));
    wide[0] = mix(wide[0], wide[1], blend);
    memcpy(out + f->offset, &wide[0], sizeof(double));
}

static void blend_record(const net_client_t *c, uint8_t *out,
    const uint8_t *older)
{
    const kind_t *k = nullptr;

    for (uint32_t t = 0; t < c->s.types; t++) {
        k = &c->s.kinds[t];
        for (uint32_t f = 0; f < k->layout.count; f++)
            blend_field(&k->layout.fields[f], out + k->at, older + k->at,
                c->blend);
    }
}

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
    blend_record(c, out, older + sizeof(uint64_t));
    return (out);
}
