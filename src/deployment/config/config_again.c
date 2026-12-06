/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static uint32_t get_phase(const deploy_t *dp, const char *name)
{
    uint32_t at = 0;

    while (at < dp->phase_count && strcmp(dp->phases[at], name))
        at++;
    return (at);
}

static bool take_cap(deploy_t *dp, const char *name)
{
    const char *key[2] = { "again", name };
    const keyed_t k = { key, 2 };
    found_t f = config_find(&dp->config, config_states_key, &k);
    uint32_t at = get_phase(dp, name);

    if (!config_say_found(&dp->config, &k, &f, ""))
        return (false);
    if (at == dp->phase_count) {
        say("refused: %s:%u: again.%s: not a name of phases\n",
            dp->config.files[f.at.file].path, f.at.line, name);
        return (false);
    }
    dp->again[at] = (uint32_t)f.at.value->whole;
    return (true);
}

bool config_again(deploy_t *dp)
{
    static const char *const AGAIN[] = { "again" };
    const keyed_t k = { AGAIN, 1 };
    manifest_names_t names = config_names(&dp->config, &k);
    found_t none = config_find(&dp->config, config_states_key, &k);
    bool taken = true;

    if (!names.lost && !names.count && !none.at.value)
        say("not stated: again\n");
    taken = !names.lost && (names.count || none.at.value);
    for (uint32_t i = 0; i < names.count; i++)
        taken = take_cap(dp, names.names[i]) && taken;
    free(names.names);
    return (taken);
}
