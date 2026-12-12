/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t take_count(rpc_call_t *call, uint32_t *count)
{
    int32_t token = json_find(call->r, call->params, "count");

    *count = 1;
    if (token >= 0 && (json_get_uint(call->r, token, count) || !*count
        || *count > call->in->rows_most))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "count is a whole number, from 1 to the rows of the inspector"));
    return (0);
}

static void put_ids(rpc_call_t *call, const uint64_t *ids, uint32_t count)
{
    const char *comma = "";

    json_put_text(call->w, "{\"ids\":[");
    for (uint32_t i = 0; i < count; i++) {
        json_put_text(call->w, comma);
        json_put_uint(call->w, ids[i]);
        comma = ",";
    }
    json_put_text(call->w, "]}");
}

int32_t world_run_spawn(rpc_call_t *call)
{
    inspector_t *in = call->in;
    uint64_t *ids = in->rows;
    uint32_t count = 0;
    int32_t code = world_check_writer(call);

    if (!code)
        code = take_count(call, &count);
    if (!code && in->source.spawn(in->source.ud, in->identity, ids, count))
        code = rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "Bridge refused the spawn: its sink tells why");
    if (!code)
        put_ids(call, ids, count);
    return (code);
}
