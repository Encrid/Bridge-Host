/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static bool all_of(const bool *calls, size_t count)
{
    bool all = true;

    for (size_t i = 0; i < count; i++)
        all &= calls[i];
    return (all);
}

static bool can_read(const inspector_source_t *s)
{
    const bool calls[] = { s->count_types, s->describe, s->list_tables,
        s->table_types, s->read_column, s->read_cells, s->read_list };

    return (all_of(calls, sizeof(calls) / sizeof(calls[0])));
}

static bool can_message(const inspector_source_t *s, bool send)
{
    const bool calls[] = { s->count_types, s->describe,
        send ? s->write != nullptr : s->read_messages != nullptr };

    return (all_of(calls, sizeof(calls) / sizeof(calls[0])));
}

static bool can_watch(const inspector_source_t *s)
{
    const bool calls[] = { s->count_types, s->describe, s->read_tick,
        s->read_changes };

    return (all_of(calls, sizeof(calls) / sizeof(calls[0])));
}

rpc_run_t world_find_method(const rpc_call_t *call, int32_t method)
{
    const inspector_source_t *s = &call->in->source;
    const bool read = can_read(s);
    const rpc_method_t methods[] = {
        { "world.types", read ? world_run_types : nullptr },
        { "world.type", read ? world_run_type : nullptr },
        { "world.tables", read ? world_run_tables : nullptr },
        { "world.watch", can_watch(s) ? world_run_watch : nullptr },
        { "world.entities", read ? world_run_entities : nullptr },
        { "world.entity", read ? world_run_entity : nullptr },
        { "world.messages", can_message(s, false) ? world_run_messages
            : nullptr },
        { "world.send", can_message(s, true) ? world_run_send : nullptr },
        { "world.query", (s->match != nullptr) + (s->count_types != nullptr)
            + (s->describe != nullptr) == 3 ? world_run_query : nullptr }
    };

    for (size_t i = 0; i < sizeof(methods) / sizeof(methods[0]); i++)
        if (json_is(call->r, method, methods[i].name))
            return (methods[i].run);
    return (world_find_systems(call, method));
}
