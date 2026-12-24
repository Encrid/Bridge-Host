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

static bool ask(void *, const char *, const char *, const char *)
{
    return (true);
}

deploy_bridge_t ends_bridge(void)
{
    return ((deploy_bridge_t){ .load = load, .reload = ends_reload,
        .unload = ends_unload, .forget = ends_forget, .ask = ask });
}
