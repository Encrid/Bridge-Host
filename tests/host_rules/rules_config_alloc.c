/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#undef malloc
#include <stdlib.h>

#include "rules_config.h"

size_t *rules_asked(void)
{
    static size_t bytes;

    return (&bytes);
}

void *rules_malloc(size_t bytes)
{
    *rules_asked() += bytes;
    return (__builtin_malloc(bytes));
}
