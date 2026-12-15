/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static const char *const EVENTS[] = { "enter", "attach", "leave", "message" };
constexpr uint32_t EVENT_COUNT = sizeof(EVENTS) / sizeof(EVENTS[0]);

static void put_events(json_writer_t *w, uint32_t events)
{
    bool first = true;

    json_put_text(w, ",\"events\":[");
    for (uint32_t i = 0; i < EVENT_COUNT; i++) {
        if (!(events >> i & 1))
            continue;
        json_put_text(w, first ? "" : ",");
        json_put_string(w, EVENTS[i]);
        first = false;
    }
    json_put_text(w, "]");
}

void world_put_system(json_writer_t *w, const bridge_system_row_t *row,
    uint32_t index)
{
    json_put_text(w, "{\"index\":");
    json_put_uint(w, index);
    json_put_text(w, ",\"module\":");
    json_put_string(w, row->identity);
    json_put_text(w, ",\"name\":");
    json_put_string(w, row->name);
    json_put_text(w, ",\"phase\":");
    if (row->phase)
        json_put_string(w, row->phase);
    else
        json_put_text(w, "null");
    json_put_text(w, ",\"level\":");
    json_put_uint(w, row->level);
    json_put_text(w, ",\"slices\":");
    json_put_uint(w, row->slices);
    put_events(w, row->events);
}

int32_t world_get_systems(rpc_call_t *call, int *count)
{
    inspector_t *in = call->in;

    *count = in->source.list_systems(in->source.ud, in->rows,
        (int)in->rows_most);
    if (*count < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the list of the systems"));
    if ((uint32_t)*count > in->rows_most)
        return (rpc_refuse(call, INSPECTOR_INTERNAL,
            "the systems pass the room of the rows"));
    return (0);
}

int32_t world_get_system(rpc_call_t *call, uint32_t *index, int *count)
{
    int32_t token = json_find(call->r, call->params, "index");
    int32_t code = 0;

    if (token < 0 || json_get_uint(call->r, token, index))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "index is a whole number of 32 bits"));
    code = world_get_systems(call, count);
    if (!code && *index >= (uint32_t)*count)
        code = rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "the world holds no system at this index");
    return (code);
}
