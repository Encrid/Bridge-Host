/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>

#include "replica.h"

bool replica_say(char *why, const char *fault, ...)
{
    va_list list;

    va_start(list, fault);
    vsnprintf(why, NET_WHY_MOST, fault, list);
    va_end(list);
    return (false);
}

int replica_fail(char *why, const char *fault, ...)
{
    va_list list;

    va_start(list, fault);
    vsnprintf(why, NET_WHY_MOST, fault, list);
    va_end(list);
    return (NET_REFUSED);
}
