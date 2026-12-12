/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static uint32_t item_size(const save_type_t *t, const bridge_description_t *d,
    const bridge_field_t *f)
{
    const bridge_description_t *sub = show_find(t, d, f);

    if (f->kind == BRIDGE_FIELD_TEXT)
        return (1);
    if (sub)
        return (sub->declaration.size);
    return (memcmp((const char *)d + f->type, "uint16_t", 8) ? 4 : 2);
}

static bool take_list(world_t *w, uint8_t *head, save_bytes_t value,
    uint32_t size)
{
    bridge_items_t h = {};
    size_t bytes = 0;

    memcpy(&h, head, sizeof(h));
    bytes = (size_t)h.count * size;
    if (!h.at)
        return (!h.count);
    if (h.at % 8 || h.at + bytes > value.len)
        return (false);
    if (w->refuse == 3 || bytes > WORLD_ARENA - w->arena_used)
        return (false);
    memcpy(w->arena + w->arena_used, (const uint8_t *)value.at + h.at, bytes);
    h.at = w->arena_used;
    w->arena_used += (uint32_t)bytes;
    memcpy(head, &h, sizeof(h));
    return (true);
}

bool world_take_lists(world_t *w, const save_type_t *t, uint8_t *cell,
    save_bytes_t value)
{
    const bridge_description_t *d = t->described[0].at;
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    bool good = true;

    for (uint32_t i = 0; good && i < d->field_count; i++)
        if (f[i].kind == BRIDGE_FIELD_TEXT || f[i].kind == BRIDGE_FIELD_LIST)
            good = take_list(w, cell + f[i].offset, value,
                item_size(t, d, &f[i]));
    return (good);
}
