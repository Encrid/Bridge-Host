/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

stops_t *stops_get(void)
{
    static stops_t stops;

    return (&stops);
}

uint32_t stops_pick(uint32_t below)
{
    uint64_t *x = &stops_get()->x;

    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return ((uint32_t)((*x >> 11) % below));
}

void stops_fail(const char *why)
{
    stops_t *g = stops_get();

    g->fault = g->fault ? g->fault : why;
}

void say(const char *, ...)
{
}

void say_part(const char *, ...)
{
}
