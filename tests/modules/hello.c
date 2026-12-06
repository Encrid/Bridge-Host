/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "hello.h"

#ifdef SAY_LEVEL
static constexpr uint32_t HELLO_LEVEL = SAY_LEVEL;
#else
static constexpr uint32_t HELLO_LEVEL = BRIDGE_LOG_INFO;
#endif

static uint32_t calls;

BRIDGE_EXPORT(say) int say(void)
{
#ifdef ONCE
    if (calls)
        return (0);
#endif
    calls++;
#ifdef END_AT
    if (calls == END_AT)
        return (BRIDGE_END);
#endif
    BRIDGE_LOG(HELLO_LEVEL, SAY, calls, 0);
    return (0);
}

BRIDGE_EXPORT(init) int init(void)
{
    int none = 0;

    BRIDGE_ADD_SYSTEM("say", "update", &none, 0, nullptr, 0, nullptr, 0);
    return (0);
}

BRIDGE_EXPORT(shutdown) int shutdown(void)
{
    return (0);
}

BRIDGE_EXPORT(reload) int reload(void)
{
    return (0);
}
