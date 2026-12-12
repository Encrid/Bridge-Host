/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge_native.h"
#include "nsave.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

static void declare_cells([[maybe_unused]] const bridge_api_t *api)
{
#ifdef CELLS
    BRIDGE_NATIVE_COMPONENT(api, "save:pin_t", pin_t, BRIDGE_DELETE,
        BRIDGE_SPARSE_SET, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_COMPONENT(api, "save:slot_t", slot_t, BRIDGE_DELETE,
        BRIDGE_DIRECT_INDEXED, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_COMPONENT(api, "save:tick_t", tick_t, BRIDGE_DELETE,
        BRIDGE_SINGLETON, BRIDGE_ON_DESTROY_REMOVE);
#endif
}

BRIDGE_NATIVE(init)
{
    BRIDGE_NATIVE_DECLARE(api, BRIDGE_STRUCT, "save:vec2_t", vec2_t,
        BRIDGE_STRIP, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_DECLARE(api, BRIDGE_ENUM, "save:team_t", team_t,
        BRIDGE_STRIP, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_COMPONENT(api, "save:body_t", body_t, BRIDGE_DELETE,
        BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_DECLARE_TAG(api, "save:body", BRIDGE_DELETE, BRIDGE_TABLE,
        BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_COMPONENT(api, "save:lit_t", lit_t, BRIDGE_DELETE,
        BRIDGE_TOGGLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_DECLARE(api, BRIDGE_STRUCT, "save:spot_t", spot_t,
        BRIDGE_STRIP, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_COMPONENT(api, "save:bag_t", bag_t, BRIDGE_DELETE,
        BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    declare_cells(api);
    return (0);
}

BRIDGE_NATIVE(reload)
{
    return (bridge_init(api));
}

BRIDGE_NATIVE(shutdown)
{
    return (0);
}
