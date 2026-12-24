/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static void rest(void)
{
    stops_t *g = stops_get();
    int did = 1;

    for (uint32_t i = 0; did > 0 && i < STOPS_LOOKS; i++) {
        did = deploy_content_look(g->c, DEPLOY_LOOK_ALL);
        stops_compare();
    }
    if (did)
        stops_fail("the looks do not come to rest");
    if (g->stopper == STOPS_NONE && bridge_run_phase(g->h.w, "a") == 1)
        stops_fail("a world stops with no record");
}

static void repair(void)
{
    stops_t *g = stops_get();
    uint32_t calm = 0;

    for (uint32_t i = 0; g->stopper != STOPS_NONE && i < STOPS_LOOKS; i++) {
        calm = 2 * g->stopper;
        calm += g->has[g->stopper] == calm;
        stops_put(g->stopper, calm);
        rest();
    }
    g->reach[REACH_REPAIRED] += g->stopper == STOPS_NONE;
    if (g->stopper != STOPS_NONE)
        stops_fail("no saved file repairs the stopped world");
}

const char *stops_check(void)
{
    stops_t *g = stops_get();

    if (!stops_open())
        stops_fail("the world or the content does not open");
    for (uint32_t i = 0; !g->fault && i < STOPS_TURNS; i++) {
        stops_change();
        rest();
        if (g->stopper != STOPS_NONE && (stops_pick(2) || !stops_pick(3)))
            repair();
    }
    if (!g->fault && g->stopper != STOPS_NONE)
        repair();
    stops_close();
    return (g->fault);
}
