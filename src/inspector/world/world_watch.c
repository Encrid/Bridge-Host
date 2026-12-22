/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t get_since(rpc_call_t *call, uint32_t from, uint32_t *since,
    int64_t *tick)
{
    int32_t token = json_find(call->r, call->params, "since");
    uint32_t given = 0;

    if (token < 0 || json_get_uint(call->r, token, since))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "since is a whole number of 32 bits"));
    if (from == 0)
        return (0);
    token = json_find(call->r, call->params, "tick");
    if (token < 0 || json_get_uint(call->r, token, &given))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "tick is a whole number of 32 bits: the tick of the first page"));
    *tick = given;
    return (0);
}

static int32_t take_changes(rpc_call_t *call, uint32_t since)
{
    inspector_t *in = call->in;
    int count = in->source.read_changes(in->source.ud, since, in->rows,
        (int)in->rows_most);

    if (count < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the changes: track_changes is off, or it "
            "cannot read"));
    if ((uint32_t)count > in->rows_most)
        return (rpc_refuse_rows(call, "the changes", (uint64_t)count));
    return (count);
}

static int32_t put_change(world_t *wd, const bridge_changed_t *c, bool first)
{
    json_writer_t *w = wd->call->w;
    bool rows = c->type == BRIDGE_CHANGED_ROWS;
    world_type_t t = {};
    int32_t code = 0;

    wd->used = 0;
    code = rows ? 0 : world_describe(wd, nullptr, c->type, &t);
    if (code)
        return (code > 0 ? world_bad(wd) : code);
    json_put_text(w, first ? "{\"table\":" : ",{\"table\":");
    json_put_uint(w, c->table);
    json_put_text(w, ",\"type\":");
    if (rows)
        json_put_text(w, "null");
    else
        json_put_bytes(w, world_text(&t, t.d->declaration.name,
            t.d->declaration.name_len), t.d->declaration.name_len);
    json_put_text(w, "}");
    return (0);
}

static int32_t take_since(rpc_call_t *call, rpc_page_t *page,
    int64_t *tick)
{
    const inspector_source_t *s = &call->in->source;
    uint32_t since = 0;
    int32_t code = rpc_get_page(call, page);
    const int64_t now = code ? 0 : s->read_tick(s->ud);

    code = code ? code : get_since(call, page->from, &since, tick);
    if (!code && now < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the tick of the world"));
    if (!code && page->from && *tick > now)
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "tick is past the tick of the world: the tick of the first page"));
    *tick = page->from ? *tick : now;
#ifdef INSPECTOR_CUT_PAGE_TICK
    *tick = now;
#endif
    return (code ? code : take_changes(call, since));
}

int32_t world_run_watch(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    const bridge_changed_t *changes = call->in->rows;
    rpc_page_t page = {};
    int64_t tick = 0;
    int32_t count = take_since(call, &page, &tick);
    int32_t code = 0;

    if (count < 0)
        return (count);
    page.count = (uint32_t)count;
    json_put_text(call->w, "{\"tick\":");
    json_put_int(call->w, tick);
    json_put_text(call->w, ",\"changes\":[");
    for (uint32_t i = page.from; !code && i < page.count
        && i - page.from < page.most; i++)
        code = put_change(&wd, &changes[i], i == page.from);
    if (!code)
        rpc_put_next(call, &page);
    return (code);
}
