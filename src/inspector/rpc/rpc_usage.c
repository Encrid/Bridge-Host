/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rpc.h"

static void put_usage_row(json_writer_t *w, const void *row, bool first)
{
    const bridge_module_usage_row_t *u = row;
    const int64_t values[] = { (int64_t)u->persistent, u->systems,
        u->observers, u->entities, u->spans, u->spans_peak };
    const char *const names[] = { ",\"persistent\":", ",\"systems\":",
        ",\"observers\":", ",\"entities\":", ",\"spans\":",
        ",\"spans_peak\":" };

    json_put_text(w, first ? "{\"identity\":" : ",{\"identity\":");
    json_put_string(w, u->identity);
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
        json_put_text(w, names[i]);
        json_put_int(w, values[i]);
    }
    json_put_text(w, "}");
}

static int take_usage(rpc_call_t *call, bridge_budget_t *used,
    bridge_budget_t *most)
{
    inspector_t *in = call->in;
    int count = in->source.module_usage(in->source.ud, in->rows,
        (int)in->rows_most);

    if (count < 0 || in->source.usage(in->source.ud, used, most))
        return (-1);
    return (count);
}

int32_t rpc_run_usage(rpc_call_t *call)
{
    bridge_budget_t used = {};
    bridge_budget_t most = {};
    rpc_page_t page = { 0, 0, 0, sizeof(bridge_module_usage_row_t) };
    int32_t code = rpc_get_page(call, &page);
    int count = code ? 0 : take_usage(call, &used, &most);

    if (code || count < 0)
        return (code ? code : rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the usage"));
    page.count = (uint32_t)count;
    json_put_text(call->w, "{");
    rpc_put_budget(call->w, "used", &used);
    json_put_text(call->w, ",");
    rpc_put_budget(call->w, "most", &most);
    json_put_text(call->w, ",\"modules\":[");
    rpc_put_rows(call, &page, put_usage_row);
    return (0);
}
