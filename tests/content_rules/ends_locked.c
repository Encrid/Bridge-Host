/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"
#include "real.h"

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

static char *read_file(uint32_t file, size_t *len)
{
    static char bytes[256];
    FILE *f = open_file(file);

    *len = f ? fread(bytes, 1, sizeof(bytes) - 1, f) : 0;
    bytes[*len] = '\0';
    return (f && !fclose(f) ? bytes : nullptr);
}

char *ends_read_file(os_folder_t *in, const char *name, size_t *len)
{
    const char *end = strstr(name, ".wasm");
    const uint32_t at = end ? (uint32_t)(end[-1] - '0') % ENDS_FILES : 0;
    ends_file_t *f = &ends_get()->files[at];

    if (strstr(name, ".toml"))
        return (real_read(in, name, len));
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
    return (read_file(at, len));
}
