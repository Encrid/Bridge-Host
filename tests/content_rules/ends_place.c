/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"

static const char KEYS[] = "phases = [\"a\"]\nagain = {}\nrounds = 1\n"
    "[content]\npaths = [\"%s.mods\", \"%s.solo/3.wasm\", \"%s.solo/4.wasm\"]\n"
    "depth = 2\nsettle = %u\ngone = %u\n[module.all]\n"
    "hot_reload = true\non_error = \"skip\"\nmax_system_failures = 1\n"
    "log_level = 6\nscratch = 1\nlog_ring = 32\nspans = 1\nspawns = \"none\"\n"
    "persistent = \"none\"\nchanges = \"none\"\nlosses = \"none\"\n"
    "[backend.wasm]\nlibrary = \"none\"\n[backend.native]\n"
    "library = \"none\"\n";

bool ends_make_place(void)
{
    ends_t *g = ends_get();
    char text[4 * ENDS_PATH + sizeof(KEYS)] = "";
    FILE *f = nullptr;
    int used = 0;

    for (uint32_t i = 0; !f && i < 1000; i++) {
        ends_name_place(i);
        f = fopen(g->deployment, "wbx");
    }
    if (!f)
        return (false);
    used = snprintf(text, sizeof(text), "presets = [\"%s\"]\n", g->presets);
    snprintf(text + used, sizeof(text) - (size_t)used, KEYS, g->folder,
        g->folder, g->folder, g->settle, g->gone);
    for (char *at = text; *at; at++)
        *at = *at == '\\' ? '/' : *at;
    fputs(text, f);
    return (!fclose(f) && ends_write_solo());
}

void ends_remove_place(void)
{
    ends_t *g = ends_get();
    char path[ENDS_PATH + 32] = "";

    g->ghost = false;
    for (uint32_t i = 0; i < ENDS_FILES; i++) {
        ends_path(path, i);
        (void)!os_path_remove(path);
    }
    for (uint32_t i = ENDS_FOLDERS; i > 0; i--) {
        ends_folder_path(path, i - 1);
        (void)!os_path_remove(path);
    }
    (void)!os_path_remove(g->deployment);
}
