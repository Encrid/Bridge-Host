/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"

void ends_unlock(void)
{
    for (uint32_t i = 0; i < ENDS_FILES; i++)
        ends_get()->files[i].locked = false;
    ends_get()->shut = SHUT_NONE;
    ends_get()->error = false;
}

char *ends_read_file(os_folder_t *, const char *name, size_t *len)
{
    static char bytes[256];
    const uint32_t at = (uint32_t)(name[0] - '0') % ENDS_FILES;
    ends_file_t *f = &ends_get()->files[at];
    char path[ENDS_PATH + 32] = "";
    FILE *file = nullptr;

    if (!strstr(name, ".wasm") || !f->there)
        return (nullptr);
    ends_get()->reads++;
    ends_get()->reach[REACH_LOCKED] += f->locked && ends_get_holder(at);
    if (f->locked)
        return (nullptr);
    f->unseen = false;
    f->gave = f->gave && !memcmp(&f->saw, &f->has, sizeof(f->has));
    f->saw = f->has;
    ends_path(path, at);
    file = fopen(path, "rb");
    *len = file ? fread(bytes, 1, sizeof(bytes) - 1, file) : 0;
    bytes[*len] = '\0';
    return (file && !fclose(file) ? bytes : nullptr);
}
