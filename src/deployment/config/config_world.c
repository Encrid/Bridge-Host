/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool take_phases(deploy_t *dp)
{
    static const char *const PHASES[] = { "phases" };
    const value_t *v = config_find_key(&dp->config, PHASES, 1).value;

    if (!v)
        return (false);
    dp->phases = host_malloc((sizeof(*dp->phases) + sizeof(*dp->again))
        * (v->count + 1));
    if (!dp->phases)
        return (false);
    dp->again = (uint32_t *)(dp->phases + v->count + 1);
    memset(dp->again, 0, sizeof(*dp->again) * (v->count + 1));
    for (uint32_t i = 0; i < v->count; i++)
        dp->phases[i] = v->items[i].text;
    dp->phase_count = v->count;
    return (true);
}

static bool take_rules(deploy_t *dp, const key_rule_t *rules, uint32_t count,
    void *into)
{
    const char *names[2] = {};
    uint32_t depth = 0;
    const value_t *v = nullptr;
    bool taken = true;

    for (uint32_t i = 0; i < count; i++) {
        if (!rules[i].width)
            continue;
        depth = config_get_names(&rules[i], names);
        v = config_find_key(&dp->config, names, depth).value;
        if (v)
            config_put(into, &rules[i], v);
        taken = v && taken;
    }
    return (taken);
}

bool config_world(deploy_t *dp)
{
    bool taken = take_phases(dp) && config_again(dp);

    taken = take_rules(dp, WORLD_KEYS, WORLD_KEY_COUNT, &dp->d) && taken;
    taken = take_rules(dp, BUDGET_KEYS, BUDGET_KEY_COUNT, &dp->d.world.budget)
        && taken;
    taken = config_ranges(dp) && taken;
    return (config_order(dp) && taken);
}
