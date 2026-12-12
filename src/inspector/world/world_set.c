/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t find_heap(world_t *wd, const world_type_t *t)
{
    const bridge_field_t *f = (const void *)(t->at + t->d->fields);
    world_type_t sub = {};
    int32_t code = 0;

    if (wd->depth >= WORLD_DEPTH_MOST)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "a type nests more than 8 types deep"));
    for (uint32_t i = 0; !code && i < t->d->field_count; i++, f++) {
        if (f->kind == BRIDGE_FIELD_TEXT || f->kind == BRIDGE_FIELD_LIST)
            return (rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
                "world.set takes no type with a list or a text"));
        if (f->kind != BRIDGE_FIELD_STRUCT)
            continue;
        code = world_field_type(wd, t, f, &sub);
        wd->depth++;
        code = code ? code : find_heap(wd, &sub);
        wd->depth--;
    }
    return (code);
}

static int32_t read_row(world_t *wd, uint64_t id)
{
    inspector_t *in = wd->call->in;
    world_place_t p = { id, 0, 0, false, {} };
    bridge_column_t c = {};
    int32_t code = world_find_place(wd->call, &p);

    if (!code && p.found && in->source.read_column(in->source.ud, p.table,
        wd->of.type, &c) > 0 && c.base)
        wd->base = (const uint8_t *)c.base + (size_t)p.row * c.stride;
    return (code);
}

static int32_t read_value(world_t *wd, const world_type_t *t, uint64_t id)
{
    const bridge_cell_t *cell = nullptr;
    int32_t code = 0;

    if (t->d->declaration.kind == BRIDGE_TAG)
        return (rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
            "a tag holds no value: attach it with world.attach"));
    code = find_heap(wd, t);
    if (!code && world_in_cells(t->d->declaration.storage)) {
        code = world_find_cell(wd, wd->of.type, id, &cell);
        wd->base = cell ? cell->value : nullptr;
    } else if (!code)
        code = read_row(wd, id);
    if (!code && !wd->base)
        code = rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
            "the entity does not carry the type");
    return (code);
}

int32_t world_run_set(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint32_t describe = call->in->describe;
    world_type_t t = {};
    uint64_t id = 0;
    uint8_t *bytes = nullptr;
    int32_t code = world_take_target(&wd, &id, &t);

    if (!code)
        code = read_value(&wd, &t, id);
    if (!code)
        code = world_build(&wd, &t, json_find(call->r, call->params, "value"),
            &bytes);
    if (!code)
        code = world_write(&wd, &(bridge_edit_t){ BRIDGE_EDIT_ATTACH,
            wd.of.type, id, bytes }, "Bridge refused the change: its sink "
            "tells why", "set");
    call->in->describe = describe;
    return (code);
}
