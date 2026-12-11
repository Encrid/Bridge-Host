/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

bool save_describe(save_world_t *w, uint32_t index)
{
    int64_t size = w->r.describe(w->r.ud, nullptr, index, (bridge_buffer_t){});
    uint8_t *at = size > 0 ? malloc((size_t)size) : nullptr;
    bridge_buffer_t room = { at, (uint64_t)size };

    if (!at)
        return (save_world_fail(w, size > 0 ? "no memory" : SAVE_BAD));
    w->described[index] = room;
    if (w->r.describe(w->r.ud, nullptr, index, room) != size
        || !save_view(&room))
        return (save_world_fail(w, SAVE_BAD));
    if (((const bridge_declaration_t *)at)->size > w->size_most)
        w->size_most = ((const bridge_declaration_t *)at)->size;
    return (true);
}
