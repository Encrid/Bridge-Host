/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

int32_t world_read_one(world_t *wd, const world_type_t *t, uint64_t id,
    int *state)
{
    inspector_t *in = wd->call->in;
    uint32_t size = t->d->declaration.size;
    uint8_t *bytes = nullptr;
    int32_t code = world_take_top(wd, size, &bytes);
    int got = code ? 0 : in->source.read_value(in->source.ud, id,
        wd->of.type, (bridge_buffer_t){ bytes, size });

    if (code)
        return (code);
    if (got == BRIDGE_READ_DEAD || !got)
        return (rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
            got ? "the entity is not alive"
            : "the entity does not carry the type"));
    if (got < 0 || got > BRIDGE_READ_DEAD)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the read of the value"));
    wd->base = bytes;
    *state = got;
    return (0);
}

static int32_t find_one(world_t *wd, uint64_t *id, world_type_t *t)
{
    char name[WORLD_NAME_MOST] = "";
    int32_t code = world_get_id(wd->call, id);

    code = code ? code : world_get_name(wd->call, name);
    code = code ? code : world_find_type(wd, name, t);
    if (!code && t->d->declaration.storage == BRIDGE_MESSAGE)
        code = rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
            "the type is a message: read it with world.messages");
    wd->of.id = *id;
    return (code);
}

static int32_t put_one(world_t *wd, const world_type_t *t, uint64_t id,
    int state)
{
    json_writer_t *w = wd->call->w;
    int32_t code = 0;

    json_put_text(w, "{\"id\":");
    json_put_uint(w, id);
    json_put_text(w, ",");
    world_put_head(w, t);
    if (t->d->declaration.storage == BRIDGE_TOGGLE)
        json_put_text(w, state == BRIDGE_READ_OFF ? ",\"on\":false"
            : ",\"on\":true");
    json_put_text(w, ",\"value\":");
    code = world_put_value(wd, t, wd->base);
    json_put_text(w, "}");
    return (code);
}

int32_t world_run_value(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint32_t describe = call->in->describe;
    world_type_t t = {};
    uint64_t id = 0;
    int state = 0;
    int32_t code = find_one(&wd, &id, &t);

    code = code ? code : world_read_one(&wd, &t, id, &state);
    code = code ? code : put_one(&wd, &t, id, state);
    call->in->describe = describe;
    return (code);
}
