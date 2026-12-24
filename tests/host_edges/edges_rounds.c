/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

static void draw_plan(edge_plan_t *p, bool lives)
{
    *p = (edge_plan_t){ .end = 1 + edges_pick(4 * EDGE_ROUNDS),
        .stop = 1 + edges_pick(EDGE_ROUNDS) };
    for (uint32_t i = 0; i < EDGE_ROUNDS; i++) {
        p->did[i] = lives || edges_pick(2);
        p->said[i] = edges_pick(3) == 0;
        p->again[i] = edges_pick(3) == 0;
    }
}

static const char *check_run(uint32_t limit)
{
    const edges_t *g = edges_get();
    const edge_plan_t *p = &g->plan;
    bool spent = strstr(g->entered, "as many as it was given") != nullptr;
    bool live = g->h.dp.d.live == BRIDGE_TRUE;

    if (limit && p->ran > limit)
        return ("a run passes its rounds");
    if (spent != ((limit && p->ran == limit) == !g->mutant)
        && (spent || (live && p->ran != p->stop && p->ran != p->end)))
        return ("a run tells the end of its rounds at another round");
    if (live && p->ran != p->stop && p->ran != p->end && p->ran != limit)
        return ("a live run ends with no cause");
    return (nullptr);
}

const char *edges_check_rounds(void)
{
    static const char *phase = "a";
    edges_t *g = edges_get();
    const bool wide = edges_pick(2);
    uint32_t limit = wide ? edges_pick(UINT32_MAX) | 1U << 31
        : edges_pick(EDGE_ROUNDS);

    memset(&g->h, 0, sizeof(g->h));
    g->entered[0] = 0;
    g->text[0] = 0;
    g->h.dp.d.rounds = limit;
    g->h.dp.d.live = edges_pick(2) ? BRIDGE_TRUE : BRIDGE_FALSE;
    g->h.dp.phases = &phase;
    g->h.dp.phase_count = 1;
    g->h.ct.dp = &g->h.dp;
    draw_plan(&g->plan, edges_pick(2));
    g->reach[wide]++;
    if (run(&g->h))
        return ("a run with no failure fails");
    return (check_run(limit));
}
