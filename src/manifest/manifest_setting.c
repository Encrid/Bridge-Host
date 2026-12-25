/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "manifest_inside.h"

static const char *const SETTINGS[] = { "settings" };

bridge_setting_t manifest_get_setting(const char *key,
    const manifest_value_t *v, const char *text)
{
    switch (v->kind) {
        case MANIFEST_WHOLE:
            return ((bridge_setting_t){ .key = key, .kind = BRIDGE_INT,
                .v.i = v->whole });
        case MANIFEST_REAL:
            return ((bridge_setting_t){ .key = key, .kind = BRIDGE_FLOAT,
                .v.f = v->real });
        case MANIFEST_FLAG:
            return ((bridge_setting_t){ .key = key, .kind = BRIDGE_BOOL,
                .v.b = v->flag });
        default:
            return ((bridge_setting_t){ .key = key, .kind = BRIDGE_STRING,
                .v.s = text });
    }
}

static bool take_setting(const manifest_module_t *m, const char *name,
    bridge_setting_t *set)
{
    const char *const names[] = { "config", name };
    const key_path_t path = { names, 2 };
    manifest_found_t found = {};
    const manifest_value_t *v = manifest_find_value(m, &path,
        MANIFEST_CHECK_SETTING, &found);

    if (!v)
        return (false);
    if (v->kind == MANIFEST_LIST)
        return (manifest_take_setting_list(m, name, v, set));
    *set = manifest_get_setting(name, v, found.text ? found.text : v->text);
    return (true);
}

static manifest_names_t split_names(const manifest_module_t *m)
{
    const char *settings = m->who->settings;
    const size_t size = strlen(settings) + 1;
    char *copy = manifest_keep(m->made, malloc(size));
    manifest_names_t got = {};
    char *name = nullptr;

    if (copy)
        got.names = malloc(sizeof(*got.names) * size);
    got.lost = !got.names;
    if (got.lost)
        return (got);
    name = strtok(strcpy(copy, settings), " ");
    while (name) {
        got.names[got.count++] = name;
        name = strtok(nullptr, " ");
    }
    manifest_drop_repeats(&got);
    return (got);
}

bool manifest_take_settings(const manifest_module_t *m,
    bridge_module_config_t *cfg)
{
    manifest_names_t declared = split_names(m);
    bridge_setting_t *set = declared.lost ? nullptr
        : manifest_keep(m->made, calloc(declared.count + 1, sizeof(*set)));
    bool taken = !declared.lost && !m->host->undeclared(m->host->ud,
        declared.names, declared.count) && set;

    if (declared.lost || !set)
        manifest_tell(m, MANIFEST_TOLD_NO_MEMORY,
            &(key_path_t){ SETTINGS, 1 }, nullptr);
    for (uint32_t i = 0; set && i < declared.count; i++)
        taken = take_setting(m, declared.names[i], &set[i]) && taken;
    cfg->settings = declared.count ? set : nullptr;
    cfg->setting_count = set ? declared.count : 0;
    free(declared.names);
    return (taken);
}
