/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static char *with_suffix(char *named)
{
    size_t len = named ? strlen(named) : 0;
    size_t end = strlen(LIBRARY_SUFFIX);
    char *whole = nullptr;

    if (!named || (len >= end && !strcmp(named + len - end, LIBRARY_SUFFIX)))
        return (named);
    whole = host_malloc(len + end + 1);
    if (whole)
        snprintf(whole, len + end + 1, "%s%s", named, LIBRARY_SUFFIX);
    free(named);
    return (whole);
}

static enum arrive get_arrive(const value_t *v)
{
    static const char *const WORDS[] = { "", "ask", "load", "leave" };

    for (uint32_t i = 1; v && i < 4; i++)
        if (!strcmp(v->text, WORDS[i]))
            return ((enum arrive)i);
    return (ARRIVE_UNSTATED);
}

static bool take_backend(deploy_t *dp, const char *name, uint32_t at)
{
    const char *const library[] = { "backend", name, "library" };
    const char *const start[] = { "content", "start", name };
    const char *const arrive[] = { "content", "arrive", name };
    said_t lib = config_find_key(&dp->config, library, 3);
    said_t first = config_find_key(&dp->config, start, 3);
    said_t way = config_find_key(&dp->config, arrive, 3);
    char *path = lib.value ? config_path(&dp->config, lib.file,
        lib.value->text) : nullptr;

    dp->held[at] = (held_t){ name, with_suffix(path), get_arrive(first.value),
        get_arrive(way.value), nullptr };
    dp->backends[at] = (bridge_backend_t){ .name = name,
        .library = dp->held[at].library };
    return (config_backend_settings(dp, at) && dp->held[at].library
        && first.value && way.value);
}

bool config_backends(deploy_t *dp)
{
    static const char *const BACKEND[] = { "backend" };
    const keyed_t under = { BACKEND, 1 };
    manifest_names_t names = config_names(&dp->config, &under);
    bool taken = !names.lost && names.count > 0;

    if (!names.lost && !names.count)
        say("not stated: backend\n");
    dp->held = host_calloc(names.count + 1, sizeof(*dp->held));
    dp->backends = host_calloc(names.count + 1, sizeof(*dp->backends));
    for (uint32_t i = 0; dp->held && dp->backends && i < names.count; i++)
        taken = take_backend(dp, names.names[i], i) && taken;
    dp->backend_count = names.count;
    free(names.names);
    return (taken && dp->held && dp->backends);
}

const held_t *get_held(const deploy_t *dp, const char *name)
{
    for (uint32_t i = 0; i < dp->backend_count; i++)
        if (!strcmp(dp->held[i].name, name))
            return (&dp->held[i]);
    return (nullptr);
}
