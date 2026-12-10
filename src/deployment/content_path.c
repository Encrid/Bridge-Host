/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static void say_ignored(content_t *c, const char *path)
{
    if (BRIDGE_DEBUG <= c->dp->d.written)
        say("ignored: %s\n", path);
    c->failed += BRIDGE_DEBUG <= c->dp->d.failing;
}

static bool is_below(const char *whole, const char *root, const char *tail)
{
    size_t len = strlen(root);
    size_t more = strlen(tail);
    char end = 0;

    if (strncmp(whole, root, len) || strncmp(whole + len, tail, more))
        return (false);
    end = whole[len + more];
    return (!end || end == '/' || end == '\\');
}

bool is_ignored(content_t *c, const char *path)
{
    char *whole = os_path_whole(path);
    char *ignored = nullptr;
    bool own = false;
    bool is = false;

    if (!whole)
        return (false);
    own = is_below(whole, c->dp->config.files[0].whole, ".d");
    for (uint32_t i = 0; !own && !is && i < c->dp->ignore_count; i++) {
        ignored = os_path_whole(c->dp->ignore[i]);
        is = ignored && is_below(whole, ignored, "");
        free(ignored);
    }
    free(whole);
    if (is)
        say_ignored(c, path);
    return (own || is);
}

char *join_path(const char *path, const char *name)
{
    size_t len = strlen(path);
    const char *between = config_folder_size(path) == len ? "" : "/";
    size_t size = len + strlen(name) + 2;
    char *full = host_calloc(size, 1);

    if (full)
        snprintf(full, size, "%s%s%s", path, between, name);
    return (full);
}
