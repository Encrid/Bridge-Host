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

static FILE *open_file(uint32_t file)
{
    char path[ENDS_PATH + 32] = "";

    ends_path(path, file);
    return (fopen(path, "rb"));
}

static void note_change(uint32_t at)
{
    ends_t *g = ends_get();
    const ends_file_t *f = &g->files[at];

    if (ends_get_holder(at) && memcmp(&f->saw, &f->has, sizeof(f->has)))
        g->changed = g->clock;
}

char *ends_read_file(os_folder_t *, const char *name, size_t *len)
{
    static char bytes[256];
    const char *end = strstr(name, ".wasm");
    const uint32_t at = end ? (uint32_t)(end[-1] - '0') % ENDS_FILES : 0;
    ends_file_t *f = &ends_get()->files[at];
    FILE *file = nullptr;

    if (!end || !f->there)
        return (nullptr);
    ends_get()->reads++;
    ends_get()->reach[REACH_LOCKED] += f->locked && ends_get_holder(at);
    if (f->locked)
        return (nullptr);
    f->unseen = false;
    note_change(at);
    f->gave = f->gave && !memcmp(&f->saw, &f->has, sizeof(f->has));
    f->saw = f->has;
    file = open_file(at);
    *len = file ? fread(bytes, 1, sizeof(bytes) - 1, file) : 0;
    bytes[*len] = '\0';
    return (file && !fclose(file) ? bytes : nullptr);
}
