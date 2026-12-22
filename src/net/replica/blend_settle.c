/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <string.h>

#include "replica.h"

double replica_get_float(const net_field_t *f, const uint8_t *at)
{
    float narrow = 0.0F;
    double wide = 0.0;

    if (f->size == sizeof(float)) {
        memcpy(&narrow, at + f->offset, sizeof(narrow));
        return ((double)narrow);
    }
    memcpy(&wide, at + f->offset, sizeof(wide));
    return (wide);
}

bool replica_put_float(const net_field_t *f, uint8_t *at, double value)
{
    const float narrow = (float)value;
    const void *bytes = f->size == sizeof(float) ? (const void *)&narrow
        : (const void *)&value;
    const bool moved = memcmp(at + f->offset, bytes, f->size) != 0;

    memcpy(at + f->offset, bytes, f->size);
    return (moved);
}

static bool near_field(const net_field_t *f, const uint8_t *out,
    const uint8_t *newest)
{
    const bool quat = f->blend == NET_BLEND_QUATERNION;
    double length = quat ? 0.0 : 1.0;
    double d = 0.0;

    for (uint32_t k = 0; quat && k < 4; k++)
        length = hypot(length, replica_get_float(&f[k], newest));
#ifdef NET_CUT_QUAT_RAW
    length = 1.0;
#endif
    if (length <= 0.0)
        return (true);
    for (uint32_t k = 0; k < (quat ? 4u : 1u); k++) {
        d = fabs(replica_get_float(&f[k], out)
            - replica_get_float(&f[k], newest) / length);
        if (f->blend == NET_BLEND_ANGLE)
            d = fmin(fmod(d, 360.0), 360.0 - fmod(d, 360.0));
        if (!(d * f[k].scale <= 0.5))
            return (false);
    }
    return (true);
}

bool replica_blend_settled(const net_layout_t *l, const uint8_t *out,
    const uint8_t *newest)
{
    const net_field_t *f = nullptr;

    for (uint32_t i = 0; i < l->count; i += f->blend == NET_BLEND_QUATERNION
        ? 4 : 1) {
        f = &l->fields[i];
        if (f->blend != NET_BLEND_NONE && !near_field(f, out, newest))
            return (false);
    }
    return (true);
}

bool replica_blend_step(const net_layout_t *l, uint8_t *out,
    const uint8_t *newest, double blend)
{
    bool moved = replica_blend_layout(l, out, newest, blend);

#ifdef NET_CUT_NEAR_ONLY
    moved = true;
#endif
    if (moved && !replica_blend_settled(l, out, newest))
        return (false);
    memcpy(out, newest, l->size);
    return (true);
}
