/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"

const save_type_t *limit_get_type(void *ud, uint32_t)
{
    return (&((const limit_t *)ud)->type);
}

uint32_t limit_find_type(void *, const char *, uint32_t)
{
    return (0);
}

bool limit_is_taken(void)
{
    save_source_t s = limit_get_source();

    return (save_size(&s) > 0);
}

int limit_read_column(void *, uint32_t, uint32_t, bridge_column_t *)
{
    return (1);
}
