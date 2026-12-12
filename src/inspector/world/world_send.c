/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

int32_t world_run_send(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint32_t describe = call->in->describe;
    world_type_t t = {};
    uint8_t *bytes = nullptr;
    char name[WORLD_NAME_MOST] = "";
    int32_t code = world_check_writer(call);

    if (!code)
        code = world_get_name(call, name);
    if (!code)
        code = world_find_message(&wd, name, &t);
    if (!code)
        code = world_build(&wd, &t, json_find(call->r, call->params, "value"),
            &bytes);
    if (!code)
        code = world_write(&wd, &(bridge_edit_t){ BRIDGE_EDIT_SEND,
            wd.of.type, 0, bytes },
            "Bridge refused the send: its sink tells why", "sent");
    call->in->describe = describe;
    return (code);
}
