/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

int32_t world_take_tables(rpc_call_t *call)
{
    inspector_t *in = call->in;
    int count = in->source.list_tables(in->source.ud, in->rows,
        (int)in->rows_most);

    if (count < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the list of the tables"));
    if ((uint32_t)count > in->rows_most)
        return (rpc_refuse_rows(call, "the tables", (uint64_t)count));
    return (count);
}

int32_t world_take_types(rpc_call_t *call, uint32_t table, uint32_t *out)
{
    inspector_t *in = call->in;
    int count = in->source.table_types(in->source.ud, table, out,
        (int)in->rows_most);

    if (count < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused to list the types of a table"));
    if ((uint32_t)count > in->rows_most)
        return (rpc_refuse_rows(call, "the types of a table",
            (uint64_t)count));
    return (count);
}

static void put_ids(rpc_call_t *call, const bridge_table_row_t *t,
    uint64_t at, const rpc_page_t *page)
{
    uint64_t end = (uint64_t)page->from + page->most;
    uint64_t first = at < page->from ? page->from - at : 0;

    for (uint64_t i = first; i < t->rows && at + i < end; i++) {
        json_put_text(call->w, at + i == page->from ? "{\"id\":"
            : ",{\"id\":");
        json_put_uint(call->w, t->ids[i]);
        json_put_text(call->w, ",\"table\":");
        json_put_uint(call->w, t->table);
        json_put_text(call->w, "}");
    }
}

int32_t world_run_entities(rpc_call_t *call)
{
    const bridge_table_row_t *tables = call->in->rows;
    rpc_page_t page = {};
    int32_t code = rpc_get_page(call, &page);
    int32_t count = code ? code : world_take_tables(call);
    uint64_t at = 0;

    if (count < 0)
        return (count);
    json_put_text(call->w, "{\"entities\":[");
    for (int32_t i = 0; i < count; i++) {
        put_ids(call, &tables[i], at, &page);
        at += tables[i].rows;
    }
    page.count = at > UINT32_MAX ? UINT32_MAX : (uint32_t)at;
    rpc_put_next(call, &page);
    return (0);
}
