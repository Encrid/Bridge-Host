/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "awaits.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

static uint32_t *get_slots(void)
{
    static uint32_t slots[3];

    return (slots);
}

BRIDGE_NATIVE(wait)
{
    static bool spawned;
    const char *path = getenv("BRIDGE_HOST_DONE");
    FILE *done = path ? fopen(path, "rb") : nullptr;
    const uint32_t *slots = get_slots();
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
    uint32_t *slots = get_slots();

    slots[0] = BRIDGE_NATIVE_COMPONENT(api, "bridge-host:mark_t", mark_t,
        BRIDGE_DELETE, BRIDGE_SPARSE_SET, BRIDGE_ON_DESTROY_REMOVE);
    slots[1] = BRIDGE_NATIVE_COMPONENT(api, "bridge-host:ping_t", ping_t,
        BRIDGE_DELETE, BRIDGE_MESSAGE, BRIDGE_ON_DESTROY_REMOVE);
    slots[2] = BRIDGE_NATIVE_DECLARE_TAG(api, "bridge-host:awaited",
        BRIDGE_DELETE, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_ADD_SYSTEM(api, "wait", "update", slots, 0, slots, 3,
        nullptr, 0);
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
