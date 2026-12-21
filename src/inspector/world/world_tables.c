/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t put_name(world_t *wd, uint32_t type, bool first)
{
    world_type_t t = {};
    int32_t code = 0;

    wd->used = 0;
    code = world_describe(wd, nullptr, type, &t);
    if (code)
        return (code > 0 ? world_bad(wd) : code);
    json_put_text(wd->call->w, first ? "" : ",");
    json_put_bytes(wd->call->w, world_text(&t, t.d->declaration.name,
        t.d->declaration.name_len), t.d->declaration.name_len);
    return (0);
}

static int32_t put_table(world_t *wd, const bridge_table_row_t *row,
    bool first)
{
    inspector_t *in = wd->call->in;
    uint32_t *types = in->places;
    int count = in->source.table_types(in->source.ud, row->table, types,
        (int)in->rows_most);
    int32_t code = 0;

    if (count < 0 || (uint32_t)count > in->rows_most)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the types of a table, or gave more than rows"));
    json_put_text(wd->call->w, first ? "{\"table\":" : ",{\"table\":");
    json_put_uint(wd->call->w, row->table);
    json_put_text(wd->call->w, ",\"rows\":");
    json_put_uint(wd->call->w, row->rows);
    json_put_text(wd->call->w, ",\"types\":[");
    for (int i = 0; !code && i < count; i++)
        code = put_name(wd, types[i], i == 0);
    json_put_text(wd->call->w, "]}");
    return (code);
}

int32_t world_run_tables(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    const bridge_table_row_t *tables = call->in->rows;
    rpc_page_t page = {};
    int32_t code = rpc_get_page(call, &page);
    int32_t count = code ? code : world_take_tables(call);

    if (count < 0)
        return (count);
    page.count = (uint32_t)count;
    json_put_text(call->w, "{\"tables\":[");
    for (uint32_t i = page.from; !code && i < page.count
        && i - page.from < page.most; i++)
        code = put_table(&wd, &tables[i], i == page.from);
    if (!code)
        rpc_put_next(call, &page);
    return (code);
}
