/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "deploy.h"

static int by_first(const void *a, const void *b)
{
    const bridge_range_t *x = a;
    const bridge_range_t *y = b;

    return ((x->first > y->first) - (x->first < y->first));
}

static bool take_part(deploy_t *dp, const char *module, const char *part,
    uint32_t *into)
{
    const char *key[3] = { "ranges", module, part };
    const keyed_t k = { key, 3 };
    found_t f = config_find(&dp->config, config_states_key, &k);

    if (!config_say_found(&dp->config, &k, &f, ""))
        return (false);
    *into = (uint32_t)f.at.value->whole;
    return (true);
}

static bool take_range(deploy_t *dp, const char *module)
{
    bridge_range_t *r = &dp->ranges[dp->range_count];
    bool taken = take_part(dp, module, "first", &r->first);

    taken = take_part(dp, module, "count", &r->count) && taken;
    r->module = strcmp(module, "host") ? module : nullptr;
    dp->range_count += taken;
    return (taken);
}

bool config_ranges(deploy_t *dp)
{
    static const char *const RANGES[] = { "ranges" };
    const keyed_t k = { RANGES, 1 };
    manifest_names_t names = config_names(&dp->config, &k);
    bool taken = !names.lost;

    if (names.count)
        dp->ranges = host_malloc(sizeof(*dp->ranges) * names.count);
    taken = taken && (!names.count || dp->ranges);
    for (uint32_t i = 0; dp->ranges && i < names.count; i++)
        taken = take_range(dp, names.names[i]) && taken;
    free(names.names);
    if (dp->range_count)
        qsort(dp->ranges, dp->range_count, sizeof(*dp->ranges), by_first);
    return (taken);
}
