/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

deploy_content_t *deploy_content_open(deploy_t *d,
    const deploy_bridge_t *bridge)
{
    content_t *c = host_calloc(1, sizeof(*c));

    if (c && content_init(c, d)) {
        c->bridge = *bridge;
        return (c);
    }
    deploy_content_close(c);
    return (nullptr);
}

int deploy_content_look(deploy_content_t *c, enum deploy_look kind)
{
    int did = 0;

    kind = content_start_look(c, kind);
    did = look(c, kind);
    c->unstarted = kind == DEPLOY_LOOK_FIRST && did < 0;
    if (kind == DEPLOY_LOOK_FIRST && did >= 0)
        c->failed += (int)content_unfound(c);
    return (did);
}

int deploy_content_failed(const deploy_content_t *c)
{
    return (c->failed);
}

void deploy_content_unload(deploy_content_t *c)
{
    content_unload_all(c);
}

void deploy_content_close(deploy_content_t *c)
{
    if (!c)
        return;
    content_free(c);
    free(c);
}
