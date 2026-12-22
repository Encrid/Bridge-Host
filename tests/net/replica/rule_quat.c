/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "replica.h"
#include "rig.h"

static void random_quat(uint64_t *s, const net_field_t *f, uint8_t *at)
{
    double q[4] = {};
    double length = 0.0;

    for (uint32_t k = 0; k < 4; k++) {
        q[k] = (double)(rig_next(s) % 2001) / 1000.0 - 1.0;
        length += q[k] * q[k];
    }
    q[3] += length > 0.0 ? 0.0 : 1.0;
    length = length > 0.0 ? sqrt(length) : 1.0;
    for (uint32_t k = 0; k < 4; k++)
        replica_put_float(&f[k], at, q[k] / length);
}

static void frames(const net_layout_t *l, uint8_t *shown,
    const uint8_t *newest, uint64_t count)
{
    const double blend = (double)(count >> 32) / 20.0;

    for (uint32_t k = 0; k < (uint32_t)count; k++) {
        replica_blend_layout(l, shown, newest, blend);
        if (replica_blend_settled(l, shown, newest))
            memcpy(shown, newest, l->size);
    }
}

static void quat_fields(net_field_t *f)
{
    for (uint32_t k = 0; k < 4; k++)
        f[k] = (net_field_t){ .scale = 1e6, .offset = 4 * k, .size = 4,
            .kind = NET_FIELD_FLOAT, .blend = k ? 0 : NET_BLEND_QUATERNION };
}

bool rig_quat_seed(uint64_t seed, uint32_t mode, char *fault)
{
    net_field_t f[4] = {};
    const net_layout_t l = { f, 4, 16 };
    uint64_t s = seed * 0x9E3779B97F4A7C15ULL + 1;
    uint64_t blend = 0;
    uint8_t newest[16] = {};
    uint8_t shown[16] = {};

    quat_fields(f);
    blend = (1 + rig_next(&s) % 18) << 32;
    random_quat(&s, f, shown);
    for (uint32_t m = 1 + (uint32_t)(rig_next(&s) % 8); m > 0; m--) {
        random_quat(&s, f, newest);
        frames(&l, shown, newest, blend | (1 + rig_next(&s) % 6));
    }
    frames(&l, shown, newest, blend | (mode & RULE_SHORT ? 0 : 400));
    snprintf(fault, RIG_FAULT_MOST, "seed %llu: a quaternion did not settle",
        (unsigned long long)seed);
    return (!memcmp(shown, newest, sizeof(shown)));
}
