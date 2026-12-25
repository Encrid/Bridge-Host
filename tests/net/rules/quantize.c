/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>

#include "rules.h"

static double quantize_input(rng_t *r, double *scale)
{
    static const double EDGES[] = { -0x1p63, 0x1p63, -0x1p63 - 2048.0, 1e300,
        -1e300 };
    double x = 0.0;
    uint64_t c = 0;

    *scale = ldexp(1.0, (int)rng_below(r, 7) - 3);
    x = (double)((int64_t)rng_below(r, 1ULL << 41) - (1LL << 40));
    c = rng_below(r, 5);
    reach_hit(R_Q_TIE + (uint32_t)c);
    if (c == 0)
        x += 0.5;
    if (c == 1)
        x = ldexp(x, 9) + (double)rng_below(r, 1U << 20) / 0x1p20;
    if (c == 2)
        x = EDGES[rng_below(r, 5)];
    if (c == 3)
        x = rng_below(r, 2) ? NAN : INFINITY;
    if (c == 4)
        *scale = rng_below(r, 2) ? -*scale * (double)rng_below(r, 2) : NAN;
    return (x);
}

static bool quantize_one(rng_t *r, bool mutant, char *fault)
{
    double scale = 0.0;
    double x = quantize_input(r, &scale);
    bool refused = !(scale > 0.0) || !(x >= -0x1p63 && x < 0x1p63);
    double oracle = mutant ? round(x) : nearbyint(x);
    int64_t q = 0;

    reach_hit(refused ? R_Q_REFUSED : R_Q_TAKEN);
    if (net_quantize(x / scale, scale, &q) != (refused ? NET_REFUSED : 0))
        return (sprintf(fault, "quantize of %.17g, scale %g: refused is not "
            "%d", x / scale, scale, refused), false);
    if (refused ? q != 0 : (double)q != oracle)
        return (sprintf(fault, "quantize of %.17g, scale %g: %lld, not %.17g",
            x / scale, scale, (long long)q, refused ? 0.0 : oracle), false);
    if (!refused && fabs(net_dequantize(q, scale) - x / scale) > 0.5 / scale)
        return (sprintf(fault, "dequantize of %lld, scale %g: too far",
            (long long)q, scale), false);
    return (true);
}

bool rule_quantize(rng_t *r, bool mutant, char *fault)
{
    for (uint32_t t = 0; t < RULES_TRIES; t++)
        if (!quantize_one(r, mutant, fault))
            return (false);
    return (true);
}
