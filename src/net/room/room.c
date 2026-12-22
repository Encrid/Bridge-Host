/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "room.h"

bool net_room(char *why, const void *const *held, const bool *skip,
    const char *const *names)
{
    for (uint32_t i = 0; names[i]; i++)
        if (!held[i] && !(skip && skip[i])) {
            snprintf(why, NET_WHY_MOST, "no memory for %s", names[i]);
            return (false);
        }
    return (true);
}
