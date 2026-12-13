/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static constexpr char REFUSED[] =
    "Bridge refused the change: its sink tells why";

int32_t world_take_target(world_t *wd, uint64_t *id, world_type_t *t)
{
    char name[WORLD_NAME_MOST] = "";
    int32_t code = world_check_writer(wd->call);

    if (!code)
        code = world_get_id(wd->call, id);
    if (!code)
        code = world_get_name(wd->call, name);
    if (!code)
        code = world_find_type(wd, name, t);
    if (!code && t->d->declaration.storage == BRIDGE_MESSAGE)
        code = rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
            "the type is a message: send it with world.send");
    wd->of.id = *id;
    return (code);
}

int32_t world_run_attach(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint32_t describe = call->in->describe;
    world_type_t t = {};
    uint64_t id = 0;
    uint8_t *bytes = nullptr;
    int32_t code = world_take_target(&wd, &id, &t);

    if (!code && t.d->declaration.kind != BRIDGE_TAG)
        code = world_build(&wd, &t, json_find(call->r, call->params, "value"),
            &bytes);
    if (!code)
        code = world_write(&wd, &(bridge_edit_t){ BRIDGE_EDIT_ATTACH,
            wd.of.type, id, bytes }, REFUSED,
            "attached");
    call->in->describe = describe;
    return (code);
}

int32_t world_run_detach(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    world_type_t t = {};
    uint64_t id = 0;
    int32_t code = world_take_target(&wd, &id, &t);

    if (!code)
        code = world_write(&wd, &(bridge_edit_t){ BRIDGE_EDIT_DETACH,
            wd.of.type, id, nullptr }, REFUSED,
            "detached");
    return (code);
}

int32_t world_run_destroy(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint64_t id = 0;
    int32_t code = world_check_writer(call);

    if (!code)
        code = world_get_id(call, &id);
    if (!code)
        code = world_write(&wd, &(bridge_edit_t){ BRIDGE_EDIT_DESTROY, 0, id,
            nullptr }, REFUSED, "destroyed");
    return (code);
}

rpc_run_t world_find_changes(const rpc_call_t *call, int32_t method)
{
    const inspector_source_t *s = &call->in->source;
    const int calls = (s->count_types != nullptr) + (s->describe != nullptr)
        + (s->write != nullptr);
    const int read = (s->read_value != nullptr);
    const int views = read + (s->count_types != nullptr)
        + (s->describe != nullptr) + (s->read_list != nullptr);
    const rpc_method_t methods[] = {
        { "world.attach", calls == 3 ? world_run_attach : nullptr },
        { "world.detach", calls == 3 ? world_run_detach : nullptr },
        { "world.destroy", s->write ? world_run_destroy : nullptr },
        { "world.spawn", s->spawn ? world_run_spawn : nullptr },
        { "world.set", calls + read == 4 ? world_run_set : nullptr },
        { "world.value", views == 4 ? world_run_value : nullptr }
    };

    for (size_t i = 0; i < sizeof(methods) / sizeof(methods[0]); i++)
        if (json_is(call->r, method, methods[i].name))
            return (methods[i].run);
    return (nullptr);
}
