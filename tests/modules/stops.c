/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

NAMED(build)
{
    return (0);
}

BRIDGE_NATIVE(hear)
{
    return (1);
}

BRIDGE_NATIVE(init)
{
    return (stops_start(api));
}

BRIDGE_NATIVE(shutdown)
{
    return (0);
}

BRIDGE_NATIVE(reload)
{
    return (stops_start(api));
}
