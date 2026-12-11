/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static bool take_tables(save_world_t *w)
{
    int count = w->r.list_tables(w->r.ud, nullptr, 0);

    if (count >= 0)
        w->tables = calloc((size_t)count + 1, sizeof(*w->tables));
    w->counts = calloc((size_t)w->type_count + 1, sizeof(*w->counts));
    if (count < 0 || (w->tables
        && w->r.list_tables(w->r.ud, w->tables, count) != count))
        return (save_world_fail(w,
            "the source refused the list of the tables"));
    if (!w->tables || !w->counts)
        return (save_world_fail(w, "no memory"));
    w->table_count = (uint32_t)count;
    return (true);
}

static bool take_room(save_world_t *w)
{
    uint64_t total = 0;

    w->first = calloc((size_t)w->type_count + 1, sizeof(*w->first));
    for (uint32_t i = 0; w->first && i < w->type_count; i++) {
        total += w->counts[i];
        w->first[i + 1] = (uint32_t)total;
        w->counts[i] = 0;
    }
    if (total > UINT32_MAX)
        return (save_world_fail(w, "the world holds more than 2^32 rows"));
    w->rows = w->first ? calloc((size_t)total + 1, sizeof(*w->rows)) : nullptr;
    if (!w->rows)
        return (save_world_fail(w, "no memory"));
    return (true);
}

static bool check_full(save_world_t *w)
{
    for (uint32_t i = 0; i < w->type_count; i++)
        if (w->first[i] + w->counts[i] != w->first[i + 1])
            return (save_world_fail(w, "the source changed while it was read"));
    return (true);
}

bool save_take_rows(save_world_t *w)
{
    return (take_tables(w) && save_walk_world(w) && take_room(w)
        && save_walk_world(w) && check_full(w));
}
