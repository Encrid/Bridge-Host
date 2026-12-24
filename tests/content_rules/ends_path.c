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
    snprintf(g->folder, ENDS_PATH, "%s.%u.mods", g->scratch, at);
    snprintf(g->solo, ENDS_PATH, "%s.%u.solo", g->scratch, at);
}

void ends_path(char *path, uint32_t file)
{
    const ends_t *g = ends_get();

    snprintf(path, ENDS_PATH + 16, "%s/%u.wasm", file < ENDS_SOLO
        ? g->folder : g->solo, file);
}

bool ends_write_solo(void)
{
    ends_t *g = ends_get();
    const ends_bytes_t JUNK = { .bytes = "junk", .len = 4 };
    char path[ENDS_PATH + 16] = "";
    bool good = !os_folder_make(g->solo);

    g->shut = false;
    g->away[0] = false;
    g->away[1] = false;
    for (uint32_t i = ENDS_SOLO; good && i < ENDS_FILES; i++) {
        ends_path(path, i);
        g->files[i].has = JUNK;
        g->files[i].there = true;
        good = !os_file_write(path, "junk", 4, 0);
    }
    return (good);
}
