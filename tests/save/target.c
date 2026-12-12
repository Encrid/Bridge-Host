/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

uint32_t world_find_type(void *ud, const char *name, uint32_t len)
{
    world_t *w = ud;

    for (uint32_t i = 0; i < w->type_count; i++)
        if (strlen(show_name(&w->types[i])) == len
            && !memcmp(show_name(&w->types[i]), name, len))
            return (i);
    return (SAVE_NONE);
}

static bool is_taken(const world_t *w, const uint64_t *ids, uint32_t count)
{
    for (uint32_t n = 0; n < count * w->spawn_count; n++)
        if (w->spawned[n % w->spawn_count] == ids[n / w->spawn_count])
            return (true);
    return (false);
}

uint32_t world_spawn(void *ud, uint64_t *ids, uint32_t count, bool keep)
{
    world_t *w = ud;
    uint32_t made = 0;
    uint32_t most = w->refuse == 4 ? 2 : count;

    if (w->refuse == 1 || (keep && is_taken(w, ids, count)))
        return (0);
    while (made < count && made < most) {
        ids[made] = keep ? ids[made] : 100 + w->spawn_count;
        w->spawned[w->spawn_count++] = ids[made++];
    }
    return (made);
}

bool world_attach(void *ud, uint64_t id, uint32_t type, save_bytes_t value)
{
    world_t *w = ud;
    world_row_t *row = &w->rows[type][w->counts[type]];
    const bridge_declaration_t *d = w->types[type].described[0].at;

    if (w->refuse == 2 || w->counts[type] == WORLD_ROWS
        || value.len < d->size)
        return (false);
    row->id = id;
    row->on = true;
    memcpy(row->cell, value.at, d->size);
    if (!world_take_lists(w, &w->types[type], row->cell, value))
        return (false);
    w->counts[type]++;
    return (true);
}
