/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static void count(int refused, bool same, uint32_t name, uint32_t stopper)
{
    stops_t *g = stops_get();

    g->reach[REACH_REFUSED] += refused != 0;
    if (refused || g->stopper == STOPS_NONE || g->stopper == stopper)
        return;
    g->reach[g->stopper == name ? REACH_SELF : REACH_OTHER]++;
    g->reach[REACH_SAME] += same;
}

static int load(void *, const bridge_artifact_t *a)
{
    stops_t *g = stops_get();
    const uint32_t stopper = g->stopper;
    const int refused = host_load(&g->h, a);

    count(refused, false, stops_name_of(a->cfg.identity), stopper);
    return (g->mutant ? 1 : refused);
}

static int reload(void *, const bridge_artifact_t *a, uint32_t modules)
{
    stops_t *g = stops_get();
    const uint32_t stopper = g->stopper;
    const uint32_t name = stops_name_of(a->cfg.identity);
    const uint32_t was = stops_get_running(name);
    const bool same = was != STOPS_NONE
        && !strcmp(stops_variant(was)->identity, a->cfg.identity);
    const int refused = host_reload(&g->h, a, modules);

    count(refused, same, name, stopper);
    g->reach[REACH_GROUP] += !refused && modules > 1 && stopper == STOPS_NONE
        && g->stopper != STOPS_NONE;
    return (refused);
}

static int unload(void *, const char *identity)
{
    return (host_unload(&stops_get()->h, identity));
}

deploy_bridge_t stops_bridge(void)
{
    return ((deploy_bridge_t){ .load = load, .reload = reload,
        .unload = unload });
}
