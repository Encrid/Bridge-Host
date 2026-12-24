/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"
#include "os.h"

static const char KEYS[] = "phases = [\"a\"]\nagain = {}\nrounds = 1\n"
    "[content]\npaths = [\"%s\"]\nsettle = %u\n[module.all]\n"
    "hot_reload = true\non_error = \"skip\"\nmax_system_failures = 1\n"
    "log_level = 6\nscratch = 1\nlog_ring = 32\nspans = 1\nspawns = \"none\"\n"
    "persistent = \"none\"\nchanges = \"none\"\nlosses = \"none\"\n"
    "[backend.wasm]\nlibrary = \"none\"\n[backend.native]\n"
    "library = \"none\"\n";

bool ends_make_place(void)
{
    ends_t *g = ends_get();
    char text[2 * ENDS_PATH + sizeof(KEYS)] = "";
    FILE *f = nullptr;
    int used = 0;

    for (uint32_t i = 0; !f && i < 1000; i++) {
        snprintf(g->deployment, ENDS_PATH, "%s.%u.toml", g->scratch, i);
        snprintf(g->folder, ENDS_PATH, "%s.%u.mods", g->scratch, i);
        f = fopen(g->deployment, "wbx");
    }
    if (!f)
        return (false);
    used = snprintf(text, sizeof(text), "presets = [\"%s\"]\n", g->presets);
    snprintf(text + used, sizeof(text) - (size_t)used, KEYS, g->folder,
        g->settle);
    for (char *at = text; *at; at++)
        *at = *at == '\\' ? '/' : *at;
    fputs(text, f);
    return (!fclose(f) && !os_folder_make(g->folder));
}

void ends_remove_place(void)
{
    const ends_t *g = ends_get();
    char path[ENDS_PATH + 16] = "";

    for (uint32_t i = 0; i < ENDS_FILES; i++) {
        snprintf(path, sizeof(path), "%s/%u.wasm", g->folder, i);
        (void)!os_path_remove(path);
    }
    (void)!os_path_remove(g->folder);
    (void)!os_path_remove(g->deployment);
}
