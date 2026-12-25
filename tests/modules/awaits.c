/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "awaits.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

static bool awaits_take(const bridge_api_t *api)
{
    const bridge_given_t *g = bridge_native_find_given(api, "done", 4);
    uint32_t len = g && g->kind == BRIDGE_GIVEN_TEXT ? g->v.text.len : 0;

    if (len == 0 || len >= AWAITS_PATH) {
        bridge_native_log(api, BRIDGE_LOG_ERR,
            &(bridge_line_t){ "no done file", 12, len, 0 });
        return (false);
    }
    memcpy(awaits_done(), bridge_native_get_private(api, g->v.text.at), len);
    awaits_done()[len] = '\0';
    return (true);
}

BRIDGE_NATIVE(wait)
{
    static bool spawned;
    FILE *done = fopen(awaits_done(), "rb");
    const uint32_t *slots = awaits_slots();
    mark_t mark = { 7 };
    ping_t ping = { 1 };
    uint64_t id = spawned ? 0 : api->spawn(api);

    if (!spawned) {
        api->attach(api, id, slots[2], BRIDGE_ZEROED);
        BRIDGE_NATIVE_ATTACH(api, id, slots[0], mark);
    }
    spawned = true;
    bridge_native_send(api, slots[1], (bridge_native_bytes_t){ &ping,
        sizeof(ping) });
    if (done)
        fclose(done);
    return (done ? BRIDGE_END : 0);
}

BRIDGE_NATIVE(init)
{
    uint32_t *slots = awaits_slots();
    uint32_t wait = 0;

    if (!awaits_take(api))
        return (1);
    slots[0] = BRIDGE_NATIVE_COMPONENT(api, "bridge-host:mark_t", mark_t,
        BRIDGE_DELETE, BRIDGE_SPARSE_SET, BRIDGE_ON_DESTROY_REMOVE);
    slots[1] = BRIDGE_NATIVE_COMPONENT(api, "bridge-host:ping_t", ping_t,
        BRIDGE_DELETE, BRIDGE_MESSAGE, BRIDGE_ON_DESTROY_REMOVE);
    slots[2] = BRIDGE_NATIVE_DECLARE_TAG(api, "bridge-host:awaited",
        BRIDGE_DELETE, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    wait = BRIDGE_NATIVE_ADD_SYSTEM(api, "wait", "update", slots, 0, slots,
        3, nullptr, 0);
    awaits_add(api, wait);
    return (0);
}

BRIDGE_NATIVE(shutdown)
{
    return (0);
}

BRIDGE_NATIVE(reload)
{
    return (0);
}
