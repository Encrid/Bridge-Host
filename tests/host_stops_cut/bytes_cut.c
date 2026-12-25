/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static bool is_refused(const char *path)
{
    const char *cut = stops_get()->cut;
    bool plain = true;

    for (const char *at = path; *at; at++)
        plain = plain && (unsigned char)*at < 0x80;
    return ((!strcmp(cut, "letters") && !plain)
        || (!strcmp(cut, "long") && strlen(path) > 260));
}

os_folder_t *open_folder_of(const char *path, const char **name)
{
    const size_t cut = config_folder_size(path);
    char *folder = config_get_folder(path);
    os_folder_t *in = nullptr;

    if (folder && !is_refused(path))
        in = os_folder_open(*folder ? folder : ".");
    *name = path + cut;
    free(folder);
    return (in);
}

char *read_whole(const char *path, size_t *len)
{
    const char *name = nullptr;
    os_folder_t *in = open_folder_of(path, &name);
    const char *bytes = in ? os_folder_read_file(in, name, len) : nullptr;
    char *data = bytes ? calloc(*len + 1, 1) : nullptr;

    if (data)
        memcpy(data, bytes, *len);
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
