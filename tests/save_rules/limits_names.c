/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"

static char *get_name(uint32_t type)
{
    static char names[LIMIT_TYPES][LIMIT_NAME];

    return (names[type]);
}

const char *limit_name(uint32_t type)
{
    return (get_name(type));
}

void limit_lengthen(uint32_t len)
{
    char *name = nullptr;

    for (uint32_t i = 0; i < LIMIT_TYPES; i++) {
        name = get_name(i);
        memset(name, 'x', len);
        memcpy(name, "t:", 2);
        name[2] = (char)('A' + i);
        name[len] = 0;
    }
}
