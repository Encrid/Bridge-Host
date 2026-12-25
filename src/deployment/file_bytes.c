/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "file_bytes.h"

os_folder_t *open_folder_of(const char *path, const char **name)
{
    char *folder = config_get_folder(path);
    os_folder_t *in = nullptr;

    if (folder)
        in = os_folder_open(*folder ? folder : ".");
    *name = path + config_folder_size(path);
    free(folder);
    return (in);
}

static char *read_plain(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    const long size = f ? file_measure(f) : -1;
    char *data = size >= 0 ? host_calloc((size_t)size + 1, 1) : nullptr;

    if (data && fread(data, 1, (size_t)size, f) != (size_t)size) {
        free(data);
        data = nullptr;
    }
    if (f)
        fclose(f);
    *len = data ? (size_t)size : 0;
    return (data);
}

char *read_whole(const char *path, size_t *len)
{
    const char *name = nullptr;
    os_folder_t *in = open_folder_of(path, &name);
    const char *bytes = in ? os_folder_read_file(in, name, len) : nullptr;
    char *data = bytes ? host_calloc(*len + 1, 1) : nullptr;

    if (!in)
        return (read_plain(path, len));
    if (data)
        memcpy(data, bytes, *len);
    else
        *len = 0;
    os_folder_close(in);
    return (data);
}

uint64_t hash_bytes(const char *bytes, size_t len)
{
    uint64_t mark = 14695981039346656037ull;

    while (len--)
        mark = (mark ^ (unsigned char)*bytes++) * 1099511628211ull;
    return (mark);
}
