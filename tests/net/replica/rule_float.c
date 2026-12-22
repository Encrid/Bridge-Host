/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "replica.h"
#include "rig.h"

static void random_pair(uint64_t *s, const net_field_t *f, uint8_t *at)
{
    (void)replica_put_float(&f[0], at, (double)(rig_next(s) % 20000001)
        / 100.0 - 100000.0);
    (void)replica_put_float(&f[1], at, (double)(rig_next(s) % 360000)
        / 1000.0);
}

bool rig_float_seed(uint64_t seed, uint32_t mode, char *fault)
{
    net_field_t f[2] = {
        { .scale = seed & 1 ? 100.0 : 1000.0, .offset = 0, .size = 4,
            .kind = NET_FIELD_FLOAT, .blend = NET_BLEND_LINEAR },
        { .scale = 1e4, .offset = 4, .size = 4, .kind = NET_FIELD_FLOAT,
            .blend = NET_BLEND_ANGLE } };
    const net_layout_t l = { f, 2, 8 };
    uint64_t s = seed * 0x9E3779B97F4A7C15ULL + 1;
    const uint64_t blend = (1 + rig_next(&s) % 18) << 40;
    uint8_t newest[8] = {};
    uint8_t shown[8] = {};

    random_pair(&s, f, shown);
    for (uint32_t m = 1 + (uint32_t)(rig_next(&s) % 8); m > 0; m--) {
        random_pair(&s, f, newest);
        rig_frames(&l, shown, newest, blend | (1 + rig_next(&s) % 6));
    }
    rig_frames(&l, shown, newest, blend | (mode & RULE_SHORT ? 0 : 400));
    snprintf(fault, RIG_FAULT_MOST, "seed %llu: a position or an angle did "
        "not settle", (unsigned long long)seed);
    return (!memcmp(shown, newest, sizeof(shown)));
}
