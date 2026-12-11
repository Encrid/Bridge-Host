/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static bool in_room(uint64_t at, uint64_t len, uint64_t size)
{
    return (at <= size && len <= size - at);
}

static bool check_type(const world_type_t *t)
{
    const bridge_description_t *d = t->d;

    if (t->size < sizeof(*d) || d->fields % 4 || d->constants % 8)
        return (false);
    return (in_room(d->fields, (uint64_t)d->field_count
        * sizeof(bridge_field_t), t->size) && in_room(d->constants,
        (uint64_t)d->constant_count * sizeof(bridge_constant_t), t->size)
        && in_room(d->declaration.name, d->declaration.name_len, t->size));
}

const char *world_text(const world_type_t *t, uint32_t at, uint32_t len)
{
    if (!in_room(at, len, t->size))
        return (nullptr);
    return ((const char *)t->at + at);
}

int32_t world_describe(world_t *wd, const char *name, uint32_t index,
    world_type_t *t)
{
    inspector_t *in = wd->call->in;
    uint8_t *at = in->described + wd->used;
    bridge_buffer_t room = { at, 0 };
    int64_t size = in->source.describe(in->source.ud, name, index, room);
    world_type_t found = { (const void *)at, at, (uint32_t)size, 0 };

    *t = (world_type_t){};
    if (size <= 0)
        return (size ? world_bad(wd) : WORLD_NONE);
    if ((uint64_t)((size + 7) & ~7LL) > in->describe - wd->used)
        return (rpc_refuse(wd->call, INSPECTOR_INTERNAL,
            "a description passes the room of describe"));
    room.len = (uint64_t)size;
    if (in->source.describe(in->source.ud, name, index, room) != size
        || !check_type(&found))
        return (world_bad(wd));
    *t = found;
    wd->used += (uint32_t)((size + 7) & ~7LL);
    return (0);
}

int32_t world_bad(world_t *wd)
{
    return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
        "the source refused a description, or gave a bad one"));
}
