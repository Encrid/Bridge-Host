/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static void make_view(deploy_t *d)
{
    const pairs_t *unloads = &d->orders[ORDER_UNLOADS];

    d->world = d->d.world;
    d->world.abi = BRIDGE_HOST_ABI;
    d->world.backends = d->backends;
    d->world.backend_count = d->backend_count;
    d->world.phases = d->phases;
    d->world.phase_count = d->phase_count;
    d->world.order = d->orders[ORDER_SYSTEMS].pairs;
    d->world.order_count = d->orders[ORDER_SYSTEMS].count;
    d->world.ranges = d->ranges;
    d->world.range_count = d->range_count;
    d->view = (deploy_view_t){ &d->world, d->again, unloads->pairs,
        unloads->count, d->d.files, (const char *const *)d->paths,
        d->path_count, d->ignore_count, (const char *const *)d->ignore,
        d->d.depth, d->d.rounds, d->d.live, d->d.usage, d->d.written,
        d->d.failing };
}

static bool take(deploy_t *d, const char *path, char *copies)
{
    bool taken = deploy_read(d, path);

    if (!taken) {
        free(copies);
        return (false);
    }
    taken = config_world(d);
    taken = deploy_finish(d, copies) && taken;
    make_view(d);
    return (taken);
}

deploy_t *deploy_open(const char *path, const char *copies)
{
    deploy_t *d = host_calloc(1, sizeof(*d));
    char *own = copies ? host_malloc(strlen(copies) + 1) : nullptr;

    if (own)
        strcpy(own, copies);
    if (d && take(d, path, own))
        return (d);
    if (!d)
        free(own);
    deploy_close(d);
    return (nullptr);
}

const deploy_view_t *deploy_get(const deploy_t *d)
{
    return (&d->view);
}

void deploy_close(deploy_t *d)
{
    if (!d)
        return;
    deploy_free(d);
    free(d);
}
