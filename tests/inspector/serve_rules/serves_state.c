/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>

#include "serves.h"

serves_t *serves_get(void)
{
    static serves_t serves;

    return (&serves);
}

uint32_t serves_pick(uint32_t below)
{
    uint64_t *x = &serves_get()->x;

    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return ((uint32_t)((*x >> 11) % below));
}

void serves_say(os_socket_t *c, const char *format, ...)
{
    va_list args;

    va_start(args);
    c->len += (size_t)vsnprintf(c->ask + c->len, sizeof(c->ask) - c->len,
        format, args);
    va_end(args);
}

void os_socket_close(os_socket_t *s)
{
    if (s)
        s->closed = true;
}
