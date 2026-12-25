/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

bool save_put_row(save_world_t *w, uint32_t type, save_row_t row)
{
    if (w->first[type] + w->counts[type] == w->first[type + 1])
        return (save_world_fail(w, "the source changed while it was read"));
    w->rows[w->first[type] + w->counts[type]++] = row;
    return (true);
}

bool save_count_rows(save_world_t *w, uint32_t type, uint32_t rows)
{
    if (save_add_rows(&w->counts[type], rows))
        return (true);
    return (save_world_fail(w, "the world holds more than 2^32 rows"));
}
