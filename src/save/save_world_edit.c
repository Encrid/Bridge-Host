/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

bool save_world_flush(void *ud)
{
    save_world_t *w = ud;
    uint32_t count = w->edit_count;

    w->edit_count = 0;
    if (!w->wr.write(w->wr.ud, w->wr.identity, w->edits, count))
        return (true);
    return (save_world_fail(w,
        "Bridge refused a list of edits: its sink tells why"));
}

uint64_t save_world_spawn(void *ud, uint64_t)
{
    save_world_t *w = ud;
    uint64_t id = 0;

    if (!w->wr.spawn(w->wr.ud, w->wr.identity, &id, 1))
        return (id);
    if (!save_world_flush(w))
        return (0);
    if (!w->wr.spawn(w->wr.ud, w->wr.identity, &id, 1))
        return (id);
    save_world_fail(w, "Bridge gave no id to spawn, even after a barrier");
    return (0);
}

bool save_world_attach(void *ud, uint64_t id, uint32_t type,
    const void *value)
{
    save_world_t *w = ud;
    uint32_t size = ((const bridge_declaration_t *)w->described[type].at)->size;
    uint8_t *room = nullptr;

    if (w->edit_count == w->wr.changes && !save_world_flush(w))
        return (false);
    if (size)
        room = w->values + (size_t)w->edit_count * w->size_most;
    if (size)
        memcpy(room, value, size);
    w->edits[w->edit_count++] = (bridge_edit_t){ BRIDGE_EDIT_ATTACH, type,
        id, room };
    return (true);
}

bool save_world_put_text(void *ud, void *cell, const char *text,
    uint32_t len)
{
    save_world_t *w = ud;
    int64_t at = len ? w->wr.alloc(w->wr.ud, w->wr.identity, text, len) : 0;
    bridge_text_t t = { (uint32_t)at, len };

    if (at < 0)
        return (save_world_fail(w,
            "Bridge refused the copy of a text: its sink tells why"));
    memcpy(cell, &t, sizeof(t));
    return (true);
}
