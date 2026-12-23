/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "rules_config.h"

const char *rules_seeds(const char *set)
{
    static const char *path = nullptr;

    if (set)
        path = set;
    return (path);
}

uint64_t rules_next(uint64_t *s)
{
    *s ^= *s << 13;
    *s ^= *s >> 7;
    *s ^= *s << 17;
    return (*s);
}

bool rules_put_file(const char *path, const char *text)
{
    FILE *f = fopen(path, "wb");

    if (!f)
        return (false);
    fputs(text, f);
    return (fclose(f) == 0);
}

void rules_make_path(char *path, size_t size, const char *name)
{
    static unsigned tag;
    unsigned at = 0;
    const char *seeds = rules_seeds(nullptr);
    const char *slash = strrchr(seeds, '/');
    const char *back = strrchr(seeds, '\\');
    int folder = 0;
    FILE *f = nullptr;

    if (back > slash)
        slash = back;
    folder = slash ? (int)(slash - seeds) + 1 : 0;
    while (!tag) {
        snprintf(path, size, "%.*scopy%u", folder, seeds, ++at);
        f = fopen(path, "wx");
        tag = f || errno != EEXIST ? at : 0;
    }
    if (f)
        fclose(f);
    snprintf(path, size, "%.*scopy%u_%s", folder, seeds, tag, name);
}

void rules_make_key(uint64_t *s, char *key, uint32_t index)
{
    int len = 1 + (int)(rules_next(s) % RULES_KEYS);

    len = index == 0 ? RULES_KEYS : len;
    len = index == 1 ? 1 : len;
    key[0] = 'z';
    key[1] = 'q';
    for (int i = 0; i < len; i++)
        key[2 + i] = (char)('a' + rules_next(s) % 26);
    key[2 + len] = '\0';
}
