/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static void find_row(const bridge_table_row_t *t, world_place_t *p)
{
    for (uint32_t r = 0; !p->found && r < t->rows; r++)
        if (t->ids[r] == p->id)
            *p = (world_place_t){ p->id, t->table, r, true, {} };
}

static int32_t find(rpc_call_t *call, world_place_t *p)
{
    const bridge_table_row_t *tables = call->in->rows;
    int32_t count = world_take_tables(call);

    for (int32_t i = 0; !p->found && i < count; i++)
        find_row(&tables[i], p);
    return (count < 0 ? count : 0);
}

static int32_t put_column(world_t *wd, const world_place_t *p,
    uint32_t type)
{
    inspector_t *in = wd->call->in;
    bridge_column_t c = {};
    world_type_t t = {};
    int32_t code = world_describe(wd, nullptr, type, &t);
    int got = code ? 0 : in->source.read_column(in->source.ud, p->table,
        type, &c);

    if (code)
        return (code > 0 ? world_bad(wd) : code);
    if (got <= 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused a column of the table"));
    world_put_head(wd->call->w, &t);
    json_put_text(wd->call->w, c.bits ? ",\"on\":" : "");
    if (c.bits)
        json_put_text(wd->call->w, c.bits[p->row / 64] >> p->row % 64 & 1
            ? "true" : "false");
    json_put_text(wd->call->w, ",\"value\":");
    return (world_put_value(wd, &t, c.base ? (const uint8_t *)c.base
        + (size_t)p->row * c.stride : nullptr));
}

static int32_t put_columns(world_t *wd, const world_place_t *p)
{
    inspector_t *in = wd->call->in;
    uint32_t *types = in->rows;
    int count = in->source.table_types(in->source.ud, p->table, types,
        (int)in->rows_most);
    int32_t code = 0;

    if (count < 0 || (uint32_t)count > in->rows_most)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the types of a table, or gave more than rows"));
    for (int i = 0; !code && i < count; i++) {
        wd->used = 0;
        json_put_text(wd->call->w, wd->shown++ ? ",{" : "{");
        code = put_column(wd, p, types[i]);
        json_put_text(wd->call->w, "}");
    }
    return (code);
}

int32_t world_run_entity(rpc_call_t *call)
{
    world_t wd = { call, 0, 0, 0, 0 };
    world_place_t p = {};
    int32_t code = world_get_id(call, &p.id);

    code = code ? code : find(call, &p);
    if (code)
        return (code);
    json_put_text(call->w, "{\"id\":");
    json_put_uint(call->w, p.id);
    json_put_text(call->w, p.found ? ",\"table\":" : ",\"table\":null");
    if (p.found)
        json_put_uint(call->w, p.table);
    json_put_text(call->w, ",\"components\":[");
    code = p.found ? put_columns(&wd, &p) : 0;
    code = code ? code : world_put_cells(&wd, p.id);
    if (!code && !p.found && !wd.shown)
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "the world shows no entity with this id"));
    json_put_text(call->w, "]}");
    return (code);
}
