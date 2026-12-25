/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"

static bool is_whole(const char *path)
{
    return (path[0] == '/' || path[0] == '\\'
        || (path[0] && path[1] == ':'));
}

char *config_path(const config_t *c, uint32_t file, const char *path)
{
    const char *folder = is_whole(path) ? "" : c->files[file].folder;
    size_t len = strlen(folder) + strlen(path) + 1;
    char *joined = host_malloc(len);

    if (joined)
        snprintf(joined, len, "%s%s", folder, path);
    return (joined);
}

static size_t get_drive_size([[maybe_unused]] const char *path)
{
#ifdef _WIN32
    return (path[0] && path[1] == ':' ? 2 : 0);
#else
    return (0);
#endif
}

size_t config_folder_size(const char *path)
{
    const char *slash = strrchr(path, '/');
    const char *back = strrchr(path, '\\');

    if (back && (!slash || back > slash))
        slash = back;
    return (slash ? (size_t)(slash - path) + 1 : get_drive_size(path));
}

char *config_get_folder(const char *path)
{
    size_t len = config_folder_size(path);
    char *folder = host_malloc(len + 1);

    if (folder)
        memcpy(folder, path, len);
    if (folder)
        folder[len] = 0;
    return (folder);
}
