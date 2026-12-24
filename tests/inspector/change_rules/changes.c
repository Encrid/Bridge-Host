/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <stdarg.h>
#include <stdio.h>

#include "changes.h"

change_t *change_get(void)
{
    static change_t change;

    return (&change);
}

uint32_t change_pick(uint32_t below)
{
    uint64_t *x = &change_get()->x;

    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return ((uint32_t)((*x >> 11) % below));
}

void change_say(const char *format, ...)
{
    change_t *c = change_get();
    va_list args;

    va_start(args);
    c->len += (size_t)vsnprintf(c->text + c->len, sizeof(c->text) - c->len,
        format, args);
    va_end(args);
}
