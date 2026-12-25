/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

ends_t *ends_get(void)
{
    static ends_t ends;

    return (&ends);
}

uint32_t ends_pick(uint32_t below)
{
    uint64_t *x = &ends_get()->x;

    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return ((uint32_t)((*x >> 11) % below));
}

void ends_fail(const char *why)
{
    ends_t *g = ends_get();

    g->fault = g->fault ? g->fault : why;
}

bool ends_refuses(void)
{
    ends_t *g = ends_get();
    const bool refuses = g->stops || !ends_pick(4);

    g->reach[REACH_STOPPED] += g->stops;
    g->now++;
    if (!refuses)
        g->worked = g->now;
    return (refuses);
}

uint64_t ends_get_now(void)
{
    return (ends_get()->clock);
}
