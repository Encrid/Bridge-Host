/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rpc.h"

static void put_module(json_writer_t *w, const void *row, bool first)
{
    const bridge_module_info_t *m = row;

    json_put_text(w, first ? "{\"identity\":" : ",{\"identity\":");
    json_put_string(w, m->identity);
    json_put_text(w, m->state == BRIDGE_RUNNING ? ",\"state\":\"running\"}"
        : ",\"state\":\"stopped\"}");
}

static int32_t run_modules(rpc_call_t *call)
{
    inspector_t *in = call->in;
    rpc_page_t page = { 0, 0, 0, sizeof(bridge_module_info_t) };
    int32_t code = rpc_get_page(call, &page);
    int count = code ? 0 : in->source.list_modules(in->source.ud, in->rows,
        (int)in->rows_most);

    if (code || count < 0)
        return (code ? code : rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the list of the modules"));
    page.count = (uint32_t)count;
    json_put_text(call->w, "{\"modules\":[");
    rpc_put_rows(call, &page, put_module);
    return (0);
}

static void put_profile_row(json_writer_t *w, const void *row, bool first)
{
    const bridge_profile_row_t *p = row;

    json_put_text(w, first ? "{\"name\":" : ",{\"name\":");
    json_put_string(w, p->name);
    json_put_text(w, ",\"calls\":");
    json_put_int(w, (int64_t)p->calls);
    json_put_text(w, ",\"nanos\":");
    json_put_int(w, (int64_t)p->nanos);
    json_put_text(w, "}");
}

static int32_t run_profile(rpc_call_t *call)
{
    inspector_t *in = call->in;
    rpc_page_t page = { 0, 0, 0, sizeof(bridge_profile_row_t) };
    int32_t code = rpc_get_page(call, &page);
    int count = code ? 0 : in->source.profile(in->source.ud, in->rows,
        (int)in->rows_most);

    if (code || count < 0)
        return (code ? code : rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the profile"));
    page.count = (uint32_t)count;
    json_put_text(call->w, "{\"rows\":[");
    rpc_put_rows(call, &page, put_profile_row);
    return (0);
}

rpc_run_t rpc_find_method(const rpc_call_t *call)
{
    const inspector_source_t *s = &call->in->source;
    const rpc_method_t methods[] = {
        { "world.modules", s->list_modules ? run_modules : nullptr },
        { "world.profile", s->profile ? run_profile : nullptr },
        { "world.usage", s->usage && s->module_usage ? rpc_run_usage
            : nullptr },
        { "world.types", world_can_read(s) ? world_run_types : nullptr },
        { "world.type", world_can_read(s) ? world_run_type : nullptr },
        { "world.entities", world_can_read(s) ? world_run_entities
            : nullptr },
        { "world.entity", world_can_read(s) ? world_run_entity : nullptr }
    };
    int32_t method = json_find(call->r, 0, "method");

    for (size_t i = 0; i < sizeof(methods) / sizeof(methods[0]); i++)
        if (json_is(call->r, method, methods[i].name))
            return (methods[i].run);
    return (nullptr);
}
