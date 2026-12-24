/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "os.h"
#include "stops_rules.h"

static const char KEYS[] = "presets = [\"%s/world.toml\", "
    "\"%s/native.toml\", \"%s/grants.toml\"]\n"
    "phases = [\"a\"]\nagain = {}\nrounds = 1\n"
    "[content]\ngone = 0\npaths = [\"%s\"]\n"
    "[content.arrive]\nnative = \"load\"\n"
    "[module.all]\nhot_reload = true\non_error = \"fail\"\n"
    "max_system_failures = 1\nspawns = 4\n"
    "[backend.native]\nlibrary = \"%s\"\n";

static void get_path(uint32_t name, char *path, size_t room)
{
    snprintf(path, room, "%s/%s%s", stops_get()->folder,
        name ? "ab" : "a", LIBRARY_SUFFIX);
}

bool stops_make_place(void)
{
    stops_t *g = stops_get();
    char text[5 * STOPS_PATH + sizeof(KEYS)] = "";
    FILE *f = nullptr;

    for (uint32_t i = 0; !f && i < 10'000; i++) {
        snprintf(g->deployment, STOPS_PATH, "%s.%u.toml", g->args[1], i);
        snprintf(g->folder, STOPS_PATH, "%s.%u.mods", g->args[1], i);
        snprintf(g->copies, STOPS_PATH, "%s.%u.copies", g->args[1], i);
        f = fopen(g->deployment, "wbx");
    }
    if (!f)
        return (false);
    snprintf(text, sizeof(text), KEYS, g->args[2], g->args[2], g->args[2],
        g->folder, g->args[3]);
    for (char *at = text; *at; at++)
        *at = *at == '\\' ? '/' : *at;
    fputs(text, f);
    return (!fclose(f) && !os_folder_make(g->folder)
        && !os_folder_make(g->copies));
}

void stops_remove_place(void)
{
    const stops_t *g = stops_get();
    char path[STOPS_PATH + 32] = "";

    for (uint32_t i = 0; i < STOPS_NAMES; i++) {
        get_path(i, path, sizeof(path));
        (void)!os_path_remove(path);
    }
    (void)!os_path_remove(g->folder);
    (void)!os_path_remove(g->copies);
    (void)!os_path_remove(g->deployment);
}

void stops_put(uint32_t name, uint32_t variant)
{
    stops_t *g = stops_get();
    char path[STOPS_PATH + 32] = "";
    bool good = true;

    get_path(name, path, sizeof(path));
    if (variant != STOPS_NONE)
        good = !os_file_write(path, g->bytes[variant], g->lens[variant], 0);
    else if (g->has[name] != STOPS_NONE)
        good = !os_path_remove(path);
    g->has[name] = variant;
    if (!good)
        stops_fail("the content is not written");
}

void stops_change(void)
{
    uint32_t variant = 0;

    for (uint32_t name = 0; name < STOPS_NAMES; name++) {
        if (stops_pick(2))
            continue;
        do {
            variant = stops_pick(STOPS_VARIANTS);
        } while (stops_variant(variant)->name != name);
        stops_put(name, stops_pick(6) ? variant : STOPS_NONE);
    }
}
