/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ngrow.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

static uint32_t *get_slot(void)
{
    static uint32_t slot;

    return (&slot);
}

BRIDGE_NATIVE(grow)
{
    grow_t g = { 1 };
    uint64_t id = api->spawn(api);

    BRIDGE_NATIVE_ATTACH(api, id, *get_slot(), g);
    return (0);
}

BRIDGE_NATIVE(init)
{
    uint32_t *slot = get_slot();

    *slot = BRIDGE_NATIVE_COMPONENT(api, "net:grow_t", grow_t,
        BRIDGE_DELETE, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
#ifndef LOOK
    BRIDGE_NATIVE_ADD_SYSTEM(api, "grow", "update", slot, 0, slot, 1,
        nullptr, 0);
#endif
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
