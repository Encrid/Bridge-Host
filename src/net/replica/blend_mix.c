/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <string.h>

#include "replica.h"

static double get_float(const net_field_t *f, const uint8_t *at)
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

static void put_float(const net_field_t *f, uint8_t *at, double value)
{
    const float narrow = (float)value;

    if (f->size == sizeof(float))
        memcpy(at + f->offset, &narrow, sizeof(narrow));
    else
        memcpy(at + f->offset, &value, sizeof(value));
}

static double mix_angle(double newest, double older, double blend)
{
    double arc = fmod(older - newest, 360.0);
    double out = 0.0;

    if (arc > 180.0)
        arc -= 360.0;
    if (arc <= -180.0)
        arc += 360.0;
    out = fmod(newest + blend * arc, 360.0);
    out += out < 0.0 ? 360.0 : 0.0;
    return (out < 360.0 ? out : 0.0);
}

static void mix_quaternion(const net_field_t *f, uint8_t *out,
    const uint8_t *older, double blend)
{
    double n[4] = {};
    double o[4] = {};
    double dot = 0.0;
    double length = 0.0;

    for (uint32_t k = 0; k < 4; k++) {
        n[k] = get_float(&f[k], out);
        o[k] = get_float(&f[k], older);
        dot += n[k] * o[k];
    }
    for (uint32_t k = 0; k < 4; k++) {
        n[k] += blend * ((dot < 0.0 ? -o[k] : o[k]) - n[k]);
        length += n[k] * n[k];
    }
    length = sqrt(length);
    for (uint32_t k = 0; k < 4; k++)
        put_float(&f[k], out, length > 0.0 ? n[k] / length : n[k]);
}

void replica_blend_layout(const net_layout_t *l, uint8_t *out,
    const uint8_t *older, double blend)
{
    const net_field_t *f = nullptr;
    double v = 0.0;

    for (uint32_t i = 0; i < l->count; i++) {
        f = &l->fields[i];
        v = f->blend ? get_float(f, out) : 0.0;
        if (f->blend == NET_BLEND_LINEAR)
            put_float(f, out, v + blend * (get_float(f, older) - v));
        if (f->blend == NET_BLEND_ANGLE)
            put_float(f, out, mix_angle(v, get_float(f, older), blend));
        if (f->blend == NET_BLEND_QUATERNION)
            mix_quaternion(f, out, older, blend);
    }
}
