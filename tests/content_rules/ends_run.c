/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

static void turn(deploy_content_t *c)
{
    ends_t *g = ends_get();
    const bool rests = ends_pick(2);
    int did = 0;

    g->stops = !ends_pick(4);
    g->clock += ends_draw_step();
    if (!ends_change())
        ends_fail("the content is not written");
    did = deploy_content_look(c, DEPLOY_LOOK_ALL);
    ends_check_gone();
    if (rests)
        ends_unlock();
    for (uint32_t i = 0; rests && (!i || did > 0) && i < ENDS_LOOKS; i++) {
        g->clock += i ? (g->settle + g->gone) * 1'000'000ULL : 0;
        did = deploy_content_look(c, DEPLOY_LOOK_NOTICES);
    }
    if (did && (rests || did < 0))
        ends_fail("the looks do not come to rest");
    if (rests)
        ends_check_rest();
}

const char *ends_check(void)
{
    const deploy_bridge_t bridge = ends_bridge();
    ends_t *g = ends_get();
    deploy_t *d = ends_make_place() ? deploy_open(g->deployment, "c") : nullptr;
    deploy_content_t *c = d ? deploy_content_open(d, &bridge) : nullptr;

    if (!c || deploy_content_look(c, DEPLOY_LOOK_FIRST) < 0)
        ends_fail("the content does not open");
    for (uint32_t i = 0; !g->fault && i < ENDS_TURNS; i++)
        turn(c);
    g->ending = true;
    if (c)
        deploy_content_unload(c);
    ends_check_run();
    deploy_content_close(c);
    deploy_close(d);
    ends_remove_place();
    return (g->fault);
}
