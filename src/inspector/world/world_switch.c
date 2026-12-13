/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

int32_t world_put_switch(rpc_call_t *call, uint32_t system)
{
    inspector_t *in = call->in;
    int on = in->source.system_on(in->source.ud, system);

    if (on < 0 || on > 1)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the state of the system"));
    json_put_text(call->w, on ? ",\"on\":true" : ",\"on\":false");
    return (0);
}

static int32_t take_switch(rpc_call_t *call, uint32_t *index, bool *on)
{
    int32_t token = json_find(call->r, call->params, "on");
    int count = 0;
    int32_t code = world_get_system(call, index, &count);
    enum json_kind kind = JSON_NULL;

    if (code)
        return (code);
    kind = token < 0 ? JSON_NULL : call->r->tokens[token].kind;
    if (kind != JSON_TRUE && kind != JSON_FALSE)
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "on is true or false"));
    *on = kind == JSON_TRUE;
    return (0);
}

int32_t world_run_switch(rpc_call_t *call)
{
    inspector_t *in = call->in;
    uint32_t index = 0;
    bool on = false;
    int32_t code = world_check_writer(call);

    code = code ? code : take_switch(call, &index, &on);
    if (code)
        return (code);
    if (in->source.set_system(in->source.ud, index, on))
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "Bridge refused the switch of the system: its sink tells why"));
    json_put_text(call->w, on ? "{\"on\":true}" : "{\"on\":false}");
    return (0);
}
