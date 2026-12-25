/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>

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

void say(const char *format, ...)
{
    char text[STOPS_PATH + 64] = "";
    va_list args;

    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (!strncmp(text, "cannot read '", 13) && strstr(text, "/local.toml'"))
        stops_get()->said++;
}

void say_part(const char *, ...)
{
}
