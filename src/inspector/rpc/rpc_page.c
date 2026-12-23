/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rpc.h"

#if defined(BH_TEST_CUT_PAGE) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_PAGE is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_PAGE
constexpr bool CUT_PAGE = true;
#else
constexpr bool CUT_PAGE = false;
#endif

static const char *const BUDGET_NAMES[] = {
    "entities", "tables", "types", "systems", "terms", "modules",
    "persistent", "columns", "sparse_sets", "direct_indexed", "references",
    "heap", "messages"
};
constexpr size_t BUDGET_COUNT = sizeof(BUDGET_NAMES) / sizeof(BUDGET_NAMES[0]);

int32_t rpc_refuse(rpc_call_t *call, int32_t code, const char *why)
{
    call->error = why;
    return (code);
}

int32_t rpc_get_page(rpc_call_t *call, rpc_page_t *page)
{
    int32_t from = json_find(call->r, call->params, "from");
    int32_t most = json_find(call->r, call->params, "most");

    page->from = 0;
    page->most = call->in->page;
    page->count = 0;
    if (from >= 0 && json_get_uint(call->r, from, &page->from))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "from is a whole number"));
    if (most >= 0 && (json_get_uint(call->r, most, &page->most)
        || !page->most || page->most > call->in->page + (CUT_PAGE ? 1U : 0U)))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "most is a whole number, from 1 to the page of the inspector"));
    return (0);
}

int32_t rpc_put_rows(rpc_call_t *call, const rpc_page_t *page,
    rpc_put_row_t put)
{
    const char *rows = call->in->rows;

    if (page->count > call->in->rows_most)
        return (rpc_refuse_rows(call, "the items of the list", page->count));
    for (uint32_t i = page->from; i < page->count && i - page->from
        < page->most; i++)
        put(call->w, rows + (size_t)i * page->size, i == page->from);
    rpc_put_next(call, page);
    return (0);
}

void rpc_put_next(rpc_call_t *call, const rpc_page_t *page)
{
    uint64_t next = (uint64_t)page->from + page->most;

    json_put_text(call->w, "],\"count\":");
    json_put_int(call->w, page->count);
    json_put_text(call->w, ",\"next\":");
    if (next < page->count)
        json_put_int(call->w, (int64_t)next);
    else
        json_put_text(call->w, "null");
    json_put_text(call->w, "}");
}

void rpc_put_budget(json_writer_t *w, const char *name,
    const bridge_budget_t *b)
{
    const int64_t values[] = { (int64_t)b->entities, b->tables, b->types,
        b->systems, b->terms, b->modules, (int64_t)b->persistent,
        (int64_t)b->columns, b->sparse_sets, b->direct_indexed,
        b->references, b->heap, b->messages };

    json_put_string(w, name);
    json_put_text(w, ":{");
    for (size_t i = 0; i < BUDGET_COUNT; i++) {
        json_put_text(w, i ? ",\"" : "\"");
        json_put_text(w, BUDGET_NAMES[i]);
        json_put_text(w, "\":");
        json_put_int(w, values[i]);
    }
    json_put_text(w, "}");
}
