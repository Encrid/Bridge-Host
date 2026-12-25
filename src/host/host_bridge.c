/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

int host_load(void *ud, const bridge_artifact_t *a)
{
    const host_t *h = ud;
    const char *identity = a->cfg.identity;
    const uintptr_t was = host_find_module(h, identity);

    return (bridge_load(h->w, a) && !host_is_placed(h, identity, was));
}

int host_reload(void *ud, const bridge_artifact_t *artifacts,
    uint32_t count)
{
    const host_t *h = ud;
    const char *identity = artifacts[0].cfg.identity;
    const uintptr_t was = host_find_module(h, identity);

    return (bridge_reload(h->w, artifacts, count)
        && !host_is_placed(h, identity, was));
}

int host_unload(void *ud, const char *identity)
{
    return (bridge_unload(((host_t *)ud)->w, identity));
}
