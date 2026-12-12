/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static int32_t send(world_t *wd, const world_type_t *t, int32_t value)
{
    inspector_t *in = wd->call->in;
    uint32_t size = t->d->declaration.size;
    uint8_t *bytes = nullptr;
    int32_t code = world_take_top(wd, size, &bytes);
    bridge_edit_t e = { BRIDGE_EDIT_SEND, wd->of.type, 0, bytes };

    if (!code) {
        memset(bytes, 0, size);
        code = world_take_value(wd, t, value, bytes);
    }
    if (!code && in->source.write(in->source.ud, in->identity, &e, 1))
        code = rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "Bridge refused the send: its sink tells why");
    if (!code)
        json_put_text(wd->call->w, "{\"sent\":true}");
    return (code);
}

int32_t world_run_send(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint32_t describe = call->in->describe;
    world_type_t t = {};
    char name[WORLD_NAME_MOST] = "";
    int32_t code = 0;

    if (!call->in->identity)
        return (rpc_refuse(call, INSPECTOR_NO_METHOD,
            "the inspector is read only: the host names no module"));
    code = world_get_name(call, name);
    if (!code)
        code = world_find_message(&wd, name, &t);
    if (!code)
        code = send(&wd, &t, json_find(call->r, call->params, "value"));
    call->in->describe = describe;
    return (code);
}
