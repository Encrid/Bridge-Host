/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

bool deploy_read(deploy_t *dp, const char *name)
{
    return (config_read(&dp->config, name) && !config_check(&dp->config));
}

bool deploy_finish(deploy_t *dp, char *copies)
{
    bool taken = false;

    dp->copies = copies;
    taken = config_backends(dp) && dp->copies;
    return (config_content(dp) && taken);
}

static void free_lists(deploy_t *dp)
{
    for (uint32_t i = 0; dp->held && i < dp->backend_count; i++) {
        free(dp->held[i].library);
        free(dp->held[i].settings);
    }
    for (uint32_t i = 0; i < dp->path_count; i++)
        free(dp->paths[i]);
    for (uint32_t i = 0; i < dp->ignore_count; i++)
        free(dp->ignore[i]);
}

void deploy_free(deploy_t *dp)
{
    free_lists(dp);
    free(dp->held);
    free(dp->copies);
    free(dp->backends);
    free(dp->phases);
    free(dp->orders[ORDER_SYSTEMS].pairs);
    free(dp->orders[ORDER_UNLOADS].pairs);
    free(dp->ranges);
    free(dp->paths);
    free(dp->ignore);
    config_free(&dp->config);
}