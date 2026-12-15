/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static int32_t run_list(rpc_call_t *call, bool observers)
{
    bridge_system_row_t *rows = call->in->rows;
    rpc_page_t page = { 0, 0, 0, sizeof(bridge_system_row_t) };
    int count = 0;
    int32_t code = rpc_get_page(call, &page);

    if (!code)
        code = world_get_systems(call, &count);
    if (code)
        return (code);
    for (int i = 0; i < count; i++) {
        if ((rows[i].phase == nullptr) != observers)
            continue;
        rows[page.count] = rows[i];
        call->in->places[page.count++] = (uint32_t)i;
    }
    json_put_text(call->w, observers ? "{\"observers\":[" : "{\"systems\":[");
    world_put_systems(call, &page);
    return (0);
}

int32_t world_run_systems(rpc_call_t *call)
{
    return (run_list(call, false));
}

int32_t world_run_observers(rpc_call_t *call)
{
    return (run_list(call, true));
}

rpc_run_t world_find_systems(const rpc_call_t *call, int32_t method)
{
    const inspector_source_t *s = &call->in->source;
    const bool list = s->list_systems != nullptr;
    const bool on = s->system_on != nullptr;
    const int calls = list + (s->system_terms != nullptr)
        + (s->system_after != nullptr) + (s->count_types != nullptr)
        + (s->describe != nullptr) + on;
    const rpc_method_t methods[] = {
        { "world.systems", list ? world_run_systems : nullptr },
        { "world.observers", list ? world_run_observers : nullptr },
        { "world.system", calls == 6 ? world_run_system : nullptr },
        { "world.switch", list + on + (s->set_system != nullptr) == 3
            ? world_run_switch : nullptr }
    };

    for (size_t i = 0; i < sizeof(methods) / sizeof(methods[0]); i++)
        if (json_is(call->r, method, methods[i].name))
            return (methods[i].run);
    return (world_find_changes(call, method));
}
