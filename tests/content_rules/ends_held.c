/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "ends.h"

bool ends_is_next(uint32_t file)
{
    const ends_file_t *f = &ends_get()->files[file];
    const ends_name_t *n = ends_get_holder(file);

    return (n && f->has.id
        && f->has.id % ENDS_NAMES == n->runs.id % ENDS_NAMES);
}

bool ends_is_held(uint32_t file)
{
    const ends_file_t *f = &ends_get()->files[file];
    const ends_name_t *n = ends_get_holder(file);

    return (ends_is_next(file) && !f->given && n->runs.hot
        && memcmp(&f->has, &n->runs, sizeof(f->has)));
}

bool ends_is_kept(uint32_t file)
{
    return (ends_is_held(file)
        || (ends_get_holder(file) && !ends_get()->files[file].there));
}
