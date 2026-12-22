/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <string.h>

#include "replica.h"

static double mix_angle(double newest, double shown, double blend)
{
    const double from = fmod(newest, 360.0);
    double arc = fmod(fmod(shown, 360.0) - from, 360.0);
    double out = 0.0;

    if (arc > 180.0)
        arc -= 360.0;
    if (arc <= -180.0)
        arc += 360.0;
    out = fmod(from + blend * arc, 360.0);
    out += out < 0.0 ? 360.0 : 0.0;
    return (out < 360.0 ? out : 0.0);
}

static void put_unit(const net_field_t *f, uint8_t *out, double *q)
{
    double top = 0.0;
    double length = 0.0;

    for (uint32_t k = 0; k < 4; k++)
        top = fabs(q[k]) > top ? fabs(q[k]) : top;
    for (uint32_t k = 0; top > 0.0 && k < 4; k++) {
        q[k] /= top;
        length += q[k] * q[k];
    }
    length = length > 0.0 ? sqrt(length) : 1.0;
    for (uint32_t k = 0; k < 4; k++)
        replica_put_float(&f[k], out, q[k] / length);
}

static void mix_quaternion(const net_field_t *f, uint8_t *out,
    const uint8_t *newest, double blend)
{
    double n[4] = {};
    double s[4] = {};
    double dot = 0.0;

    for (uint32_t k = 0; k < 4; k++) {
        n[k] = replica_get_float(&f[k], newest);
        s[k] = replica_get_float(&f[k], out);
        dot += n[k] * s[k];
    }
    for (uint32_t k = 0; k < 4; k++)
        n[k] = n[k] * (1.0 - blend) + (dot < 0.0 ? -s[k] : s[k]) * blend;
    put_unit(f, out, n);
}

static void mix_field(const net_field_t *f, uint8_t *out,
    const uint8_t *newest, double blend)
{
    double n = 0.0;
    double s = 0.0;

    if (f->blend == NET_BLEND_NONE) {
        memcpy(out + f->offset, newest + f->offset, f->size);
        return;
    }
    if (f->blend == NET_BLEND_QUATERNION) {
        mix_quaternion(f, out, newest, blend);
        return;
    }
    n = replica_get_float(f, newest);
    s = replica_get_float(f, out);
    replica_put_float(f, out, f->blend == NET_BLEND_ANGLE ? mix_angle(n, s,
        blend) : n * (1.0 - blend) + s * blend);
}

void replica_blend_layout(const net_layout_t *l, uint8_t *out,
    const uint8_t *newest, double blend)
{
    const net_field_t *f = nullptr;

    for (uint32_t i = 0; i < l->count; i += f->blend == NET_BLEND_QUATERNION
        ? 4 : 1) {
        f = &l->fields[i];
        mix_field(f, out, newest, blend);
    }
}
