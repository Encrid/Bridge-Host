/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "nchanged.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

BRIDGE_NATIVE(watch)
{
    bridge_native_log(api, BRIDGE_LOG_INFO,
        &(bridge_line_t){ "watched", 7, 0, 0 });
    return (0);
}

BRIDGE_NATIVE(init)
{
    bridge_term_t t = { 0, BRIDGE_READ, BRIDGE_CHANGED, 0 };

    t.slot = BRIDGE_NATIVE_COMPONENT(api, "bridge-host:Seen", seen_t,
        BRIDGE_DELETE, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_ADD_SYSTEM(api, "watch", "update", &t, 1, nullptr, 0,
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
