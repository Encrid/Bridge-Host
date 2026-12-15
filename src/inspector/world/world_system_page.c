/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static void put_system(json_writer_t *w, const bridge_system_row_t *s,
    uint32_t index, bool first)
{
    json_put_text(w, first ? "" : ",");
    world_put_system(w, s, index);
    json_put_text(w, ",\"terms\":");
    json_put_uint(w, s->terms);
    json_put_text(w, "}");
}

void world_put_systems(rpc_call_t *call, const rpc_page_t *page)
{
    const bridge_system_row_t *rows = call->in->rows;

    for (uint32_t i = page->from; i < page->count && i - page->from
        < page->most; i++)
        put_system(call->w, &rows[i], call->in->places[i], i == page->from);
    rpc_put_next(call, page);
}
