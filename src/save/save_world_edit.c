/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "save.h"

bool save_world_flush(void *ud)
{
    save_world_t *w = ud;
    uint32_t count = w->edit_count;

    w->edit_count = 0;
    w->values_used = 0;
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

static uint8_t *take_room(save_world_t *w, size_t len)
{
    size_t need = (len + 7) & ~(size_t)7;
    uint8_t *values = nullptr;

    if (w->values_used + need > w->values_most && w->edit_count
        && !save_world_flush(w))
        return (nullptr);
    if (need > w->values_most) {
        values = realloc(w->values, need);
        if (!values)
            return (save_world_fail(w, "no memory"), nullptr);
        w->values = values;
        w->values_most = need;
    }
    w->values_used += need;
    return (w->values + w->values_used - need);
}

bool save_world_attach(void *ud, uint64_t id, uint32_t type,
    save_bytes_t value)
{
    save_world_t *w = ud;
    uint8_t *room = nullptr;

    if (w->edit_count == w->wr.changes && !save_world_flush(w))
        return (false);
    room = value.len ? take_room(w, value.len) : nullptr;
    if (value.len && !room)
        return (false);
    if (room)
        memcpy(room, value.at, value.len);
    return (save_world_queue(w, (bridge_edit_t){ BRIDGE_EDIT_ATTACH, type,
        id, room }));
}
