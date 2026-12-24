/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "file_bytes.h"
#include "host_alloc.h"

char *read_whole(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    char *data = nullptr;
    long size;

    if (!f)
        return (nullptr);
    size = file_measure(f);
    data = size >= 0 ? host_calloc((size_t)size + 1, 1) : nullptr;
    if (data && fread(data, 1, (size_t)size, f) != (size_t)size) {
        free(data);
        data = nullptr;
    }
    fclose(f);
    *len = data ? (size_t)size : 0;
    return (data);
}

uint64_t hash_bytes(const char *bytes, size_t len)
{
    uint64_t mark = 14695981039346656037ull;

    while (len--)
        mark = (mark ^ (unsigned char)*bytes++) * 1099511628211ull;
    return (mark);
}
