/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

bridge_world_t *bridge_create(const bridge_config_t *, bridge_sink_fn_t,
    void *ud)
{
    return (ud);
}

int bridge_destroy(bridge_world_t *)
{
    return (0);
}

int deploy_content_look(deploy_content_t *, enum deploy_look)
{
    const edge_plan_t *p = &edges_get()->plan;

    return (p->did[p->ran]);
}

int run_phase(host_t *h, uint32_t)
{
    edge_plan_t *p = &edges_get()->plan;

    h->counts.said += p->said[p->ran];
    h->ended = ++p->ran == p->end;
    return (0);
}

bool os_signal_is_caught(void)
{
    const edge_plan_t *p = &edges_get()->plan;

    return (p->ran == p->stop);
}
