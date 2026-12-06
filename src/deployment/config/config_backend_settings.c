/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool take_setting(deploy_t *dp, const char *const *key,
    bridge_setting_t *set)
{
    said_t said = config_find_key(&dp->config, key, 3);

    if (said.value)
        *set = manifest_get_setting(key[2], said.value,
            said.value->text);
    return (said.value != nullptr);
}

bool config_backend_settings(deploy_t *dp, uint32_t at)
{
    const char *key[3] = { "backend", dp->held[at].name, nullptr };
    const keyed_t under = { key, 2 };
    manifest_names_t names = config_names(&dp->config, &under);
    bridge_setting_t *set = host_calloc(names.count + 2, sizeof(*set));
    uint32_t count = 0;
    bool taken = set && !names.lost;

    for (uint32_t i = 0; set && i < names.count; i++) {
        key[2] = names.names[i];
        if (strcmp(key[2], "library"))
            taken = take_setting(dp, key, &set[count++]) && taken;
    }
    if (set && !strcmp(dp->held[at].name, "native"))
        set[count++] = (bridge_setting_t){ "copies", BRIDGE_STRING, {},
            { .s = dp->copies } };
    dp->held[at].settings = set;
    dp->backends[at].settings = set;
    dp->backends[at].setting_count = count;
    free(names.names);
    return (taken);
}
