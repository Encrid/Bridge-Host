/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static const char *const FIELD_KINDS[] = { "", "bool", "char", "int8",
    "uint8", "int16", "uint16", "int32", "uint32", "int64", "uint64", "float",
    "double", "enum", "bitmask", "text", "struct", "ref_keep", "ref_clear",
    "ref_cascade", "list" };

static void put_row(json_writer_t *w, const world_type_t *t,
    const bridge_field_t *f)
{
    json_put_text(w, "{\"name\":");
    json_put_bytes(w, world_text(t, f->name, f->name_len), f->name_len);
    json_put_text(w, ",\"kind\":");
    json_put_string(w, FIELD_KINDS[f->kind]);
    json_put_text(w, ",\"offset\":");
    json_put_uint(w, f->offset);
    json_put_text(w, ",\"count\":");
    json_put_uint(w, f->count);
    json_put_text(w, ",\"type\":");
    if (f->type_len)
        json_put_bytes(w, world_text(t, f->type, f->type_len), f->type_len);
    else
        json_put_text(w, "null");
    json_put_text(w, "}");
}

static int32_t put_fields(world_t *wd, const world_type_t *t)
{
    const bridge_field_t *f = (const void *)(t->at + t->d->fields);

    json_put_text(wd->call->w, ",\"fields\":[");
    for (uint32_t i = 0; i < t->d->field_count; i++, f++) {
        if (!world_text(t, f->name, f->name_len)
            || !world_text(t, f->type, f->type_len)
            || f->kind > BRIDGE_FIELD_LIST)
            return (world_bad(wd));
        json_put_text(wd->call->w, i ? "," : "");
        put_row(wd->call->w, t, f);
    }
    return (0);
}

static int32_t put_constants(world_t *wd, const world_type_t *t)
{
    const bridge_constant_t *c = (const void *)(t->at + t->d->constants);
    json_writer_t *w = wd->call->w;

    json_put_text(w, "],\"constants\":[");
    for (uint32_t i = 0; i < t->d->constant_count; i++, c++) {
        if (!world_text(t, c->name, c->name_len))
            return (world_bad(wd));
        json_put_text(w, i ? ",{\"name\":" : "{\"name\":");
        json_put_bytes(w, world_text(t, c->name, c->name_len), c->name_len);
        json_put_text(w, ",\"value\":");
        json_put_int(w, c->value);
        json_put_text(w, "}");
    }
    json_put_text(w, "]}");
    return (0);
}

int32_t world_run_type(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    world_type_t t = {};
    char name[WORLD_NAME_MOST] = "";
    int32_t code = world_get_name(call, name);

    if (!code)
        code = world_describe(&wd, name, 0, &t);
    if (code)
        return (code > 0 ? rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "the world holds no type of this name") : code);
    json_put_text(call->w, "{");
    world_put_head(call->w, &t);
    code = put_fields(&wd, &t);
    return (code ? code : put_constants(&wd, &t));
}
