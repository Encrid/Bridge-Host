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

bool world_is_free(void *ud, uint64_t id)
{
    world_t *w = ud;

    for (uint32_t i = 0; i < w->spawn_count; i++)
        if (w->spawned[i] == id)
            return (false);
    return (true);
}

uint64_t world_spawn(void *ud, uint64_t id)
{
    world_t *w = ud;

    if (w->refuse == 1 || !world_is_free(ud, id))
        return (0);
    w->spawned[w->spawn_count] = id ? id + (w->refuse == 4) * 1000
        : 100 + w->spawn_count;
    return (w->spawned[w->spawn_count++]);
}

bool world_attach(void *ud, uint64_t id, uint32_t type, const void *value)
{
    world_t *w = ud;
    world_row_t *row = &w->rows[type][w->counts[type]];

    if (w->refuse == 2 || w->counts[type] == WORLD_ROWS)
        return (false);
    row->id = id;
    row->on = true;
    memcpy(row->cell, value,
        ((const bridge_declaration_t *)w->types[type].described[0].at)->size);
    w->counts[type]++;
    return (true);
}

bool world_put_text(void *ud, void *cell, const char *text, uint32_t len)
{
    world_t *w = ud;
    bridge_text_t t = { w->arena_used, len };

    if (w->refuse == 3 || len > WORLD_ARENA - w->arena_used)
        return (false);
    memcpy(w->arena + w->arena_used, text, len);
    memcpy(cell, &t, sizeof(t));
    w->arena_used += len;
    return (true);
}
