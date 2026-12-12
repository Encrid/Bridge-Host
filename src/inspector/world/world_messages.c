/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t put_page(world_t *wd, const world_type_t *t,
    const uint8_t *values, rpc_page_t *page)
{
    int32_t code = 0;

    json_put_text(wd->call->w, "{\"messages\":[");
    for (uint32_t i = page->from; !code && i < page->count
        && i - page->from < page->most; i++) {
        json_put_text(wd->call->w, i > page->from ? "," : "");
        wd->base = values + (size_t)i * t->d->declaration.size;
        code = world_put_value(wd, t, wd->base);
    }
    if (!code)
        rpc_put_next(wd->call, page);
    return (code);
}

static int32_t put_messages(world_t *wd, const world_type_t *t,
    rpc_page_t *page)
{
    inspector_t *in = wd->call->in;
    uint32_t type = wd->of.type;
    uint32_t size = t->d->declaration.size;
    uint8_t *values = nullptr;
    int count = in->source.read_messages(in->source.ud, type, nullptr, 0);
    int32_t code = 0;

    if (count < 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the messages"));
    code = world_take_top(wd, (uint64_t)count * size, &values);
    if (!code && in->source.read_messages(in->source.ud, type, values,
        (uint32_t)count * size) != count)
        code = rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source changed while it was read");
    page->count = (uint32_t)count;
    return (code ? code : put_page(wd, t, values, page));
}

int32_t world_run_messages(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    uint32_t describe = call->in->describe;
    world_type_t t = {};
    rpc_page_t page = {};
    char name[WORLD_NAME_MOST] = "";
    int32_t code = rpc_get_page(call, &page);

    if (!code)
        code = world_get_name(call, name);
    if (!code)
        code = world_find_message(&wd, name, &t);
    if (!code)
        code = put_messages(&wd, &t, &page);
    call->in->describe = describe;
    return (code);
}
