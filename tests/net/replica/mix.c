/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "replica.h"
#include "rig.h"

static void take_four(float *at, char **text)
{
    for (uint32_t k = 0; k < 4; k++)
        at[k] = strtof(*text + 1, text);
}

static void take_fields(net_field_t *fields, uint32_t mark)
{
    for (uint32_t k = 0; k < 4; k++)
        fields[k] = (net_field_t){ .scale = 1e6, .offset = 4 * k, .size = 4,
            .kind = NET_FIELD_FLOAT, .blend = (uint8_t)(k && mark > 1 ? 0
            : mark) };
}

static double length(const float *q)
{
    double sum = 0.0;

    for (uint32_t k = 0; k < 4; k++)
        sum += (double)q[k] * q[k];
    return (sqrt(sum));
}

int rig_mix(const char *arg)
{
    net_field_t fields[4] = {};
    const net_layout_t l = { fields, 4, sizeof(float[4]) };
    char why[NET_WHY_MOST] = "";
    char *text = nullptr;
    const double blend = strtod(arg, &text);
    float n[4] = {};
    float o[4] = {};

    take_fields(fields, (uint32_t)strtoul(text + 1, &text, 10));
    take_four(n, &text);
    take_four(o, &text);
    if (net_layout_check(&l, why)) {
        printf("mix: %s\n", why);
        return (0);
    }
    replica_blend_layout(&l, (uint8_t *)n, (const uint8_t *)o, blend);
    printf("mix: %.6g %.6g %.6g %.6g, length %.6g\n", (double)n[0],
        (double)n[1], (double)n[2], (double)n[3], length(n));
    return (0);
}
