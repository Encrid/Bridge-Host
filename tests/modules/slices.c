/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "hello.h"

BRIDGE_EXPORT(cut) int cut(void)
{
    bridge_slice_t s = bridge_get_slice();

    BRIDGE_LOG(BRIDGE_LOG_INFO, "slice", s.slice, s.slices);
#ifdef GOES_ON
    return (0);
#else
    return (BRIDGE_END);
#endif
}

BRIDGE_EXPORT(init) int init(void)
{
    int none = 0;

    BRIDGE_ADD_SYSTEM_AS("cut", "update", &none, 0, nullptr, 0, nullptr, 0,
        BRIDGE_IDLE_RUN, BRIDGE_RUN_SPLIT);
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
