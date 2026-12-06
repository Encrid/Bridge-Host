/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

int host_load(void *ud, const bridge_artifact_t *a)
{
    return (bridge_load(((host_t *)ud)->w, a));
}

int host_reload(void *ud, const bridge_artifact_t *artifacts,
    uint32_t count)
{
    return (bridge_reload(((host_t *)ud)->w, artifacts, count));
}

int host_unload(void *ud, const char *identity)
{
    return (bridge_unload(((host_t *)ud)->w, identity));
}
