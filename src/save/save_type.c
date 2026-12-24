/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

uint32_t save_count_type(const save_type_t *t, uint64_t steps[2])
{
    const uint32_t count = save_check_type(t)
        ? save_count_next(t, &steps[0], SAVE_LISTS) : SAVE_NONE;

    if (count == SAVE_NONE
        || save_count_next(t, &steps[1], SAVE_REFS) == SAVE_NONE)
        return (SAVE_NONE);
    return (count);
}

bool save_is_deep(const save_type_t *t)
{
    save_seen_t seen = {};

    save_list_fields(t, nullptr, &seen, SAVE_LISTS);
    return (seen.deep);
}
