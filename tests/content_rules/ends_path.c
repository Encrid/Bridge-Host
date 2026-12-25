/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "ends.h"

void ends_name_place(uint32_t at)
{
    ends_t *g = ends_get();

    snprintf(g->deployment, ENDS_PATH, "%s.%u.toml", g->scratch, at);
    snprintf(g->folder, ENDS_PATH, "%s.%u", g->scratch, at);
}

void ends_folder_path(char *path, uint32_t folder)
{
    static const char *const ENDS[ENDS_FOLDERS] = { ".mods", ".solo",
        ".mods/sub" };

    snprintf(path, ENDS_PATH + 16, "%s%s", ends_get()->folder, ENDS[folder]);
}

void ends_path(char *path, uint32_t file)
{
    char folder[ENDS_PATH + 16] = "";

    ends_folder_path(folder, ends_folder_of(file));
    snprintf(path, ENDS_PATH + 32, "%s/%s%u.wasm", folder,
        file + 1 == ENDS_SUB ? "sub" : "", file);
}

bool ends_write_solo(void)
{
    ends_t *g = ends_get();
    const ends_bytes_t JUNK = { .bytes = "junk", .len = 4 };
    char path[ENDS_PATH + 32] = "";
    bool good = true;

    g->shut = SHUT_NONE;
    g->error = false;
    g->late = !ends_pick(4);
    for (uint32_t i = 0; i < ENDS_FOLDERS; i++) {
        ends_folder_path(path, i);
        g->away[i] = false;
        good = good && !os_folder_make(path);
    }
    for (uint32_t i = ENDS_SOLO; good && i < ENDS_FILES; i++) {
        ends_path(path, i);
        g->files[i].has = JUNK;
        g->files[i].there = true;
        good = !os_file_write(path, "junk", 4, 0);
    }
    return (good);
}
