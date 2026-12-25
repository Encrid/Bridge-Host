/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

static int look(deploy_content_t *c, enum deploy_look kind)
{
    ends_meet();
    return (deploy_content_look(c, kind));
}

static void rest(deploy_content_t *c, int did)
{
    ends_t *g = ends_get();
    enum deploy_look kind = DEPLOY_LOOK_NOTICES;

    for (uint32_t i = 0; (i < 2 || did > 0) && i < ENDS_LOOKS; i++) {
        kind = i && ends_is_blind() ? DEPLOY_LOOK_ALL : DEPLOY_LOOK_NOTICES;
        if (i)
            ends_unlock();
        g->clock += i ? (g->settle + g->gone) * 1'000'000ULL : 0;
        did = look(c, kind);
    }
    if (did)
        ends_fail("the looks do not come to rest");
    ends_check_rest();
    ends_check_idle(c);
}

static void turn(deploy_content_t *c)
{
    ends_t *g = ends_get();
    const bool rests = ends_pick(2);
    int did = 0;

    g->stops = !ends_pick(4);
    g->clock += ends_draw_step();
    if (!ends_change())
        ends_fail("the content is not written");
    g->shut = ends_pick(5) % 3;
    g->error = !ends_pick(4);
    did = look(c, DEPLOY_LOOK_ALL);
    ends_check_gone();
    if (did < 0)
        ends_fail("a look fails");
    if (rests)
        rest(c, did);
}

const char *ends_check(void)
{
    const deploy_bridge_t bridge = ends_bridge();
    ends_t *g = ends_get();
    deploy_t *d = ends_make_place() ? deploy_open(g->deployment, "c") : nullptr;
    deploy_content_t *c = d ? deploy_content_open(d, &bridge) : nullptr;

    if (!c || deploy_content_look(c, DEPLOY_LOOK_FIRST) < 0)
        ends_fail("the content does not open");
    g->late = false;
    g->changed = 0;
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
