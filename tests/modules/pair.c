/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "pair.h"

BRIDGE_MODULE;

#ifdef MANIFEST_SECTION
[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;
#endif

static bool said;

BRIDGE_FUNC(say)
{
    if (!said)
        BRIDGE_LOG(BRIDGE_LOG_INFO, SAY, WIDE, 0);
    said = true;
    return (0);
}

static int declare_all(void)
{
    int none = 0;

    BRIDGE_COMPONENT("bridge-host:Shared", shared_t, BRIDGE_STRIP,
        BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_ADD_SYSTEM("say", "update", &none, 0, nullptr, 0, nullptr, 0);
    return (0);
}

BRIDGE_FUNC(init)
{
    return (declare_all());
}

BRIDGE_FUNC(shutdown)
{
    return (0);
}

BRIDGE_FUNC(reload)
{
    if (FAIL)
        return (1);
    return (declare_all());
}
