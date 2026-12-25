/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "many.h"

many_t *many_get(void)
{
    static many_t all;

    return (&all);
}

int many_strncmp(const char *a, const char *b, size_t len)
{
    size_t at = 0;

    while (at < len && a[at] && a[at] == b[at])
        at++;
    many_get()->work += at + 1;
    return (at == len ? 0 : (unsigned char)a[at] - (unsigned char)b[at]);
}

int many_strcmp(const char *a, const char *b)
{
    return (many_strncmp(a, b, SIZE_MAX));
}

size_t many_strnlen(const char *text, size_t most)
{
    size_t len = 0;

    while (len < most && text[len])
        len++;
    many_get()->work += len + 1;
    return (len);
}

void *many_realloc(void *block, size_t size)
{
    many_get()->work += size;
    return (__builtin_realloc(block, size));
}
