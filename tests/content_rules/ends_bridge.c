/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

static int load(void *, const bridge_artifact_t *a)
{
    ends_t *g = ends_get();
    ends_name_t *n = ends_name_of(a->cfg.identity);
    const uint32_t at = (uint32_t)(n - g->names);

    if (n->mode != ENDS_FREE)
        ends_fail("a module loads before the last one of its name ends");
    if (g->waits != ENDS_NONE && g->waits != at)
        ends_fail("a refused module whose file stays is forgotten");
    *n = (ends_name_t){ .mode = ends_refuses() ? ENDS_REFUSED : ENDS_LOADED,
        .id = ends_id_of(a->cfg.identity) };
    g->last = at;
    g->waits = ENDS_NONE;
    return (n->mode == ENDS_REFUSED);
}

static int reload(void *, const bridge_artifact_t *a, uint32_t count)
{
    bool refuses = ends_refuses();

    for (uint32_t i = 0; i < count; i++)
        if (ends_name_of(a[i].cfg.identity)->mode != ENDS_LOADED) {
            ends_fail("a reload names a module that is not loaded");
            refuses = true;
        }
    for (uint32_t i = 0; !refuses && i < count; i++)
        ends_name_of(a[i].cfg.identity)->id = ends_id_of(a[i].cfg.identity);
    return (refuses);
}

static bool ask(void *, const char *, const char *, const char *)
{
    return (true);
}

deploy_bridge_t ends_bridge(void)
{
    return ((deploy_bridge_t){ .load = load, .reload = reload,
        .unload = ends_unload, .forget = ends_forget, .ask = ask });
}
