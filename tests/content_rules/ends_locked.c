/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>
#include <stdio.h>

#include "ends.h"

void ends_unlock(void)
{
    for (uint32_t i = 0; i < ENDS_FILES; i++)
        ends_get()->files[i].locked = false;
}

char *ends_read_file(os_folder_t *, const char *name, size_t *len)
{
    static char bytes[256];
    const uint32_t at = (uint32_t)(name[0] - '0');
    ends_t *g = ends_get();
    ends_file_t *f = &g->files[at];
    char path[ENDS_PATH + 16] = "";
    FILE *file = nullptr;

    f->unseen = f->there && f->locked;
    g->reach[REACH_LOCKED] += f->unseen && ends_get_holder(at);
    if (f->unseen)
        return (nullptr);
    f->saw = f->has;
    ends_path(path, at);
    file = fopen(path, "rb");
    *len = file ? fread(bytes, 1, sizeof(bytes) - 1, file) : 0;
    bytes[*len] = '\0';
    return (file && !fclose(file) ? bytes : nullptr);
}
