/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>

#include "replication.h"

static double round_even(double x)
{
    double r = floor(x);
    double d = x - r;

    if (d > 0.5 || (d == 0.5 && fmod(r, 2.0) != 0.0))
        r += 1.0;
    return (r);
}

int net_quantize(double value, double scale, int64_t *q)
{
    double x = value * scale;

    *q = 0;
    if (!(scale > 0.0) || !(x >= -0x1p63 && x < 0x1p63))
        return (NET_REFUSED);
    *q = (int64_t)round_even(x);
    return (0);
}

double net_dequantize(int64_t q, double scale)
{
    return ((double)q / scale);
}
