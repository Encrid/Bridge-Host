/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

#if defined(BH_TEST_CUT_COUNT_TEXT) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_COUNT_TEXT is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_COUNT_TEXT
static const char COUNT_REFUSED[] = "the source refused the types";
#else
static const char COUNT_REFUSED[] = "the source refused the count of the types";
#endif

static int32_t put_listed(world_t *wd, uint32_t index, bool first)
{
    world_type_t t = {};
    int32_t code = 0;

    wd->used = 0;
    code = world_describe(wd, nullptr, index, &t);
    if (code)
        return (code > 0 ? world_bad(wd) : code);
    json_put_text(wd->call->w, first ? "{\"index\":" : ",{\"index\":");
    json_put_uint(wd->call->w, index);
    json_put_text(wd->call->w, ",");
    world_put_head(wd->call->w, &t);
    json_put_text(wd->call->w, "}");
    return (0);
}

int32_t world_run_types(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    rpc_page_t page = {};
    int32_t code = rpc_get_page(call, &page);
    int count = code ? 0 : call->in->source.count_types(call->in->source.ud);

    if (code || count < 0)
        return (code ? code : rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            COUNT_REFUSED));
    page.count = (uint32_t)count;
    json_put_text(call->w, "{\"types\":[");
    for (uint32_t i = page.from; !code && i < page.count
        && i - page.from < page.most; i++)
        code = put_listed(&wd, i, i == page.from);
    if (!code)
        rpc_put_next(call, &page);
    return (code);
}

