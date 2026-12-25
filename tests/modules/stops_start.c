/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops.h"

int stops_start(const bridge_api_t *api)
{
    bridge_term_t t = { 0, BRIDGE_READ, BRIDGE_OPTIONAL, 0 };

    t.slot = BRIDGE_NATIVE_COMPONENT(api, "stops:shared", shared_t,
        BRIDGE_DELETE, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_ADD_SYSTEM(api, TEXT(build), "a", &t, 1, nullptr, 0,
        nullptr, 0);
#ifdef HEARS
    t.oper = BRIDGE_AND;
    BRIDGE_NATIVE_OBSERVER(api, "hear", BRIDGE_ON_ENTER, &t, 1, nullptr, 0,
        nullptr, 0);
#endif
#ifdef GIVES
    BRIDGE_NATIVE_ATTACH(api, api->spawn(api), t.slot, (shared_t){ 1 });
#endif
#ifdef BREAKS
    return (1);
#else
    return (0);
#endif
}
