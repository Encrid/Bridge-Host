/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static bool is_name(const world_type_t *t, const char *name)
{
    const bridge_declared_t *d = &t->d->declaration;

    return (strlen(name) == d->name_len
        && !memcmp(world_text(t, d->name, d->name_len), name, d->name_len));
}

int32_t world_find_type(world_t *wd, const char *name, world_type_t *t)
{
    inspector_t *in = wd->call->in;
    int count = in->source.count_types(in->source.ud);
    int32_t code = 0;

    if (count < 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the count of the types"));
    for (wd->of.type = 0; wd->of.type < (uint32_t)count; wd->of.type++) {
        wd->used = 0;
        code = world_describe(wd, nullptr, wd->of.type, t);
        if (code)
            return (code > 0 ? world_bad(wd) : code);
        if (is_name(t, name))
            return (0);
    }
    return (rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
        "the world holds no type of this name"));
}

int32_t world_find_message(world_t *wd, const char *name, world_type_t *t)
{
    int32_t code = world_find_type(wd, name, t);

    if (!code && t->d->declaration.storage != BRIDGE_MESSAGE)
        code = rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
            "the type is no message");
    return (code);
}

int32_t world_take_top(world_t *wd, uint64_t len, uint8_t **out)
{
    inspector_t *in = wd->call->in;
    uint64_t room = (len + 7) & ~7ULL;

    if (room > in->describe - wd->used)
        return (rpc_refuse(wd->call, INSPECTOR_INTERNAL,
            "the values pass the room of describe"));
    in->describe -= (uint32_t)room;
    *out = in->described + in->describe;
    return (0);
}
