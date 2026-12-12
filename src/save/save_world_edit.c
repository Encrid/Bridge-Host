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

bool save_world_queue(save_world_t *w, bridge_edit_t e)
{
    if (w->edit_count == w->wr.changes && !save_world_flush(w))
        return (false);
    w->edits[w->edit_count++] = e;
    return (true);
}

uint32_t save_world_spawn(void *ud, uint64_t *ids, uint32_t count,
    bool keep)
{
    save_world_t *w = ud;
    uint32_t made = 0;

    if (keep && !w->wr.spawn_at(w->wr.ud, ids, count))
        made = count;
    while (!keep && made < count
        && !w->wr.spawn(w->wr.ud, w->wr.identity, &ids[made], 1))
        made++;
    if (made < count)
        save_world_fail(w, "Bridge refused a spawn: its sink tells why");
    return (made);
}

bool save_world_attach(void *ud, uint64_t id, uint32_t type,
    const void *value)
{
    save_world_t *w = ud;
    uint32_t size = ((const bridge_declaration_t *)w->described[type].at)->size;
    uint8_t *room = nullptr;

    if (!save_world_queue(w, (bridge_edit_t){ BRIDGE_EDIT_ATTACH, type, id,
        nullptr }))
        return (false);
    room = w->values + (size_t)(w->edit_count - 1) * w->size_most;
    if (size)
        w->edits[w->edit_count - 1].value = memcpy(room, value, size);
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
