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

static void take_four(const net_field_t *fields, uint8_t *at, char **text)
{
    for (uint32_t k = 0; k < 4; k++)
        replica_put_float(&fields[k], at, strtod(*text + 1, text));
}

static void take_fields(net_field_t *fields, uint32_t mark, uint32_t size)
{
    for (uint32_t k = 0; k < 4; k++)
        fields[k] = (net_field_t){ .scale = 1e6, .offset = size * k,
            .size = size, .kind = NET_FIELD_FLOAT, .blend = (uint8_t)(k
            && mark > 1 ? 0 : mark) };
}

static void show(const net_field_t *fields, const uint8_t *at)
{
    double q[4] = {};
    double sum = 0.0;

    for (uint32_t k = 0; k < 4; k++) {
        q[k] = replica_get_float(&fields[k], at);
        sum += q[k] * q[k];
    }
    printf("mix: %.6g %.6g %.6g %.6g, length %.6g\n", q[0], q[1], q[2], q[3],
        sqrt(sum));
}

int rig_mix(const char *arg)
{
    net_field_t fields[4] = {};
    char why[NET_WHY_MOST] = "";
    char *text = nullptr;
    const double blend = strtod(arg, &text);
    const uint32_t mark = (uint32_t)strtoul(text + 1, &text, 10);
    const uint32_t size = strtoul(text + 1, &text, 10) == 8 ? 8 : 4;
    const net_layout_t l = { fields, 4, 4 * size };
    uint8_t newest[32] = {};
    uint8_t shown[32] = {};

    take_fields(fields, mark, size);
    take_four(fields, newest, &text);
    take_four(fields, shown, &text);
    if (net_layout_check(&l, why))
        printf("mix: %s\n", why);
    else
        replica_blend_layout(&l, shown, newest, blend);
    show(fields, shown);
    return (0);
}
