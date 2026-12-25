/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"
#include "os.h"

constexpr uint32_t GONE_WAIT = 250;

static bool add_path(char ***paths, uint32_t *count, char *path)
{
    char *whole = path ? os_path_whole(path) : nullptr;
    char *other = nullptr;
    char **more = nullptr;
    bool same = false;

    for (uint32_t i = 0; whole && !same && i < *count; i++) {
        other = os_path_whole((*paths)[i]);
        same = other && !strcmp(other, whole);
        free(other);
    }
    free(whole);
    if (!same && path)
        more = host_realloc(*paths, sizeof(*more) * (*count + 1));
    if (more)
        *paths = more;
    if (more)
        (*paths)[(*count)++] = path;
    else
        free(path);
    return (same || more);
}

static bool collect(const deploy_t *dp, const char *field, char ***paths,
    uint32_t *count)
{
    const char *const names[] = { "content", field };
    const keyed_t k = { names, 2 };
    said_t said = {};
    bool kept = true;

    *paths = nullptr;
    *count = 0;
    for (uint32_t f = 0; f < dp->config.count; f++) {
        if (!config_states_key(&dp->config.files[f], &k, &said))
            continue;
        for (uint32_t i = 0; i < said.value->count; i++)
            kept &= add_path(paths, count, config_path(&dp->config, f,
                said.value->items[i].text));
    }
    return (kept);
}

static bool find_wait(const deploy_t *dp, const char *field, uint32_t *wait)
{
    const char *const names[] = { "content", field };
    const keyed_t k = { names, 2 };
    const found_t f = config_find(&dp->config, config_states_key, &k);

    if (f.at.value)
        *wait = (uint32_t)f.at.value->whole;
    return (!f.other.value || config_say_found(&dp->config, &k, &f, ""));
}

bool config_content(deploy_t *dp)
{
    bool kept = collect(dp, "paths", &dp->paths, &dp->path_count);

    dp->d.settle = 0;
    dp->d.gone = GONE_WAIT;
    kept &= find_wait(dp, "settle", &dp->d.settle);
    kept &= find_wait(dp, "gone", &dp->d.gone);
    kept &= collect(dp, "ignore", &dp->ignore, &dp->ignore_count);
    if (kept && !dp->path_count)
        say("not stated: content.paths\n");
    return (kept && dp->path_count > 0);
}

int config_load(const deploy_t *dp, const char *identity, const char *prefix)
{
    const char *const own[] = { "content", "load", identity };
    const char *const all[] = { "content", "load", "all" };
    keyed_t k = { own, 3 };
    found_t f = config_find(&dp->config, config_states_key, &k);

    if (!f.at.value) {
        k.names = all;
        f = config_find(&dp->config, config_states_key, &k);
    }
    if (!config_say_found(&dp->config, &k, &f, prefix))
        return (-1);
    return (f.at.value->flag ? 1 : 0);
}
