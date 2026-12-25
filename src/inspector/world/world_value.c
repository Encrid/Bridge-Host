/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t put_enum(world_t *wd, const world_type_t *t,
    const uint8_t *value)
{
    const bridge_constant_t *c = (const void *)(t->at + t->d->constants);
    const char *name = nullptr;
    int64_t v = world_read_int(value, t->d->declaration.size, true);
    int64_t u = world_read_int(value, t->d->declaration.size, false);

    for (uint32_t i = 0; i < t->d->constant_count; i++, c++) {
        name = world_text(t, c->name, c->name_len);
        if (!name)
            return (world_bad(wd));
        if (c->value == v || c->value == u) {
            json_put_bytes(wd->call->w, name, c->name_len);
            return (0);
        }
    }
    json_put_int(wd->call->w, v);
    return (0);
}

static int32_t put_bitmask(world_t *wd, const world_type_t *t,
    const uint8_t *value)
{
    const bridge_constant_t *c = (const void *)(t->at + t->d->constants);
    uint64_t v = (uint64_t)world_read_int(value, t->d->declaration.size, false);
    uint64_t rest = v;

    json_put_text(wd->call->w, "[");
    for (uint32_t i = 0; i < t->d->constant_count; i++, c++) {
        if (!world_text(t, c->name, c->name_len))
            return (world_bad(wd));
        if (c->value && (v & (uint64_t)c->value) == (uint64_t)c->value) {
            json_put_text(wd->call->w, rest == v ? "" : ",");
            json_put_bytes(wd->call->w, world_text(t, c->name, c->name_len),
                c->name_len);
            rest &= ~(uint64_t)c->value;
        }
    }
    json_put_text(wd->call->w, rest && rest != v ? "," : "");
    if (rest)
        json_put_uint(wd->call->w, rest);
    json_put_text(wd->call->w, "]");
    return (0);
}

static int32_t put_struct(world_t *wd, const world_type_t *t,
    const uint8_t *value)
{
    const bridge_field_t *f = (const void *)(t->at + t->d->fields);
    const char *name = nullptr;
    int32_t code = 0;

    json_put_text(wd->call->w, "{");
    for (uint32_t i = 0; !code && i < t->d->field_count; i++, f++) {
        name = world_text(t, f->name, f->name_len);
        if (!name)
            return (world_bad(wd));
        json_put_text(wd->call->w, i ? "," : "");
        json_put_bytes(wd->call->w, name, f->name_len);
        json_put_text(wd->call->w, ":");
        code = world_put_field(wd, t, f, value);
    }
    json_put_text(wd->call->w, "}");
    return (code);
}

int32_t world_put_value(world_t *wd, const world_type_t *t,
    const uint8_t *value)
{
    enum bridge_kind kind = t->d->declaration.kind;
    uint32_t size = t->d->declaration.size;

    if (wd->depth > WORLD_DEPTH_MOST)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "a type nests more than 8 types deep"));
    if (kind == BRIDGE_STRUCT)
        return (put_struct(wd, t, value));
    if ((kind == BRIDGE_ENUM || kind == BRIDGE_BITMASK) && size - 1 > 7)
        return (world_bad(wd));
    if (kind == BRIDGE_ENUM)
        return (put_enum(wd, t, value));
    if (kind == BRIDGE_BITMASK)
        return (put_bitmask(wd, t, value));
    json_put_text(wd->call->w, "true");
    return (0);
}
