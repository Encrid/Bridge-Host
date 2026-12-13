/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static uint32_t find_slot(void *ud, const char *name, uint32_t len)
{
    world_names_t *n = ud;
    inspector_t *in = n->wd.call->in;
    int count = in->source.count_types(in->source.ud);
    world_type_t t = {};

    if (count < 0 && !n->code)
        n->code = rpc_refuse(n->wd.call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the count of the types");
    for (uint32_t i = 0; !n->code && i < (uint32_t)count; i++) {
        n->wd.used = 0;
        n->code = world_describe(&n->wd, nullptr, i, &t);
        if (n->code)
            n->code = n->code > 0 ? world_bad(&n->wd) : n->code;
        else if (t.d->declaration.name_len == len && !memcmp(world_text(&t,
            t.d->declaration.name, len), name, len))
            return (i);
    }
    return (INSPECTOR_NO_SLOT);
}

static int32_t get_text(rpc_call_t *call, char *text)
{
    int32_t token = json_find(call->r, call->params, "query");
    const json_token_t *t = token < 0 ? nullptr : &call->r->tokens[token];
    const char *at = t ? call->r->text + t->start : nullptr;
    bool good = t && t->kind == JSON_STRING
        && t->len - 1 < WORLD_QUERY_MOST - 1;

    if (!good || memchr(at, '\\', t->len))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "query is a string of 1 to 1023 bytes, with no escape"));
    memcpy(text, at, t->len);
    text[t->len] = '\0';
    return (0);
}

static int32_t compile(rpc_call_t *call, bridge_system_term_t *out,
    uint32_t *count)
{
    char text[WORLD_QUERY_MOST] = "";
    bridge_term_t terms[WORLD_TERMS_MOST] = {};
    world_names_t n = { { call, {}, nullptr, nullptr, 0, 0, 0, 0 }, 0, 0 };
    inspector_names_t names = { find_slot, &n };
    inspector_query_t q = { &names, terms, WORLD_TERMS_MOST, 0, {} };
    int32_t code = get_text(call, text);
    int failed = code ? 0 : inspector_compile(text, &q);

    if (code || n.code)
        return (code ? code : n.code);
    if (failed) {
        memcpy(call->in->fault, q.fault.text, sizeof(call->in->fault));
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS, call->in->fault));
    }
    for (uint32_t i = 0; i < q.count; i++)
        out[i] = (bridge_system_term_t){ terms[i].slot, terms[i].access,
            terms[i].oper, 0 };
    *count = q.count;
    return (0);
}

static int32_t put_ids(rpc_call_t *call, rpc_page_t *page, int count)
{
    const uint64_t *ids = call->in->rows;
    uint64_t end = (uint64_t)page->from + page->most;

    page->count = (uint32_t)count;
    if ((end < page->count ? end : page->count) > call->in->rows_most)
        return (rpc_refuse(call, INSPECTOR_INTERNAL,
            "the page passes the rows of the inspector"));
    json_put_text(call->w, "{\"entities\":[");
    for (uint32_t i = page->from; i < page->count
        && i - page->from < page->most; i++) {
        json_put_text(call->w, i == page->from ? "" : ",");
        json_put_uint(call->w, ids[i]);
    }
    rpc_put_next(call, page);
    return (0);
}

int32_t world_run_query(rpc_call_t *call)
{
    inspector_t *in = call->in;
    bridge_system_term_t terms[WORLD_TERMS_MOST] = {};
    bridge_match_t query = { terms, 0, 0 };
    rpc_page_t page = {};
    int32_t code = rpc_get_page(call, &page);
    int count = 0;

    code = code ? code : compile(call, terms, &query.count);
    if (code)
        return (code);
    count = in->source.match(in->source.ud, &query, in->rows,
        (int)in->rows_most);
    if (count < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "Bridge refused the query: its sink tells why"));
    return (put_ids(call, &page, count));
}
