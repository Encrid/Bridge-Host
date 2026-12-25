/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "os.h"
#include "stops_rules.h"

static void add_name(char *path, const char *first, const char *last)
{
    static const char *const LETTERS[] = { "a", "\xc3\xa9",
        "\xe6\x97\xa5\xe6\x9c\xac", "\xf0\x9f\x8e\xae",
        "\xef\xbc\x82 x" };
    const uint32_t count = 1 + stops_pick(6);
    uint32_t kind = 0;

    strcat(path, first);
    for (uint32_t i = 0; i < count; i++) {
        kind = stops_pick(5);
        stops_get()->reach[REACH_PLAIN + kind]++;
        strcat(path, LETTERS[kind]);
    }
    strcat(path, last);
}

static bool make_base(void)
{
    stops_t *g = stops_get();
    char path[STOPS_PATH + 32] = "";
    FILE *f = nullptr;

    for (uint32_t i = 0; !f && i < 10'000; i++) {
        snprintf(g->base, STOPS_PATH, "%s.%u", g->args[1], i);
        snprintf(path, sizeof(path), "%s.mark", g->base);
        f = fopen(path, "wbx");
    }
    snprintf(g->copies, STOPS_PATH, "%s.copies", g->base);
    snprintf(g->folder, STOPS_PATH, "%s.place", g->base);
    return (f && !fclose(f) && !os_folder_make(g->copies)
        && !os_folder_make(g->folder));
}

bool stops_make_folders(void)
{
    stops_t *g = stops_get();
    const uint64_t x = g->x;
    bool good = make_base();

    add_name(g->folder, "/w", "");
    good = good && !os_folder_make(g->folder);
    strcpy(g->program, g->folder);
    add_name(g->program, "/h", ".toml");
    for (uint32_t i = 0; i < 2; i++) {
        snprintf(g->folder + strlen(g->folder), 160, "/%0130u", i);
        good = good && !os_folder_make(g->folder);
    }
    strcpy(g->preset, g->folder);
    strcpy(g->deployment, g->folder);
    add_name(g->preset, "/p", ".toml");
    add_name(g->deployment, "/d", ".toml");
    add_name(g->folder, "/m", "");
    g->drive = stops_pick(2);
    g->x = x;
    return (good && !os_folder_make(g->folder));
}

void stops_remove_place(void)
{
    static const char *const ENDS[] = { "place", "copies", "mark" };
    char path[STOPS_PATH + 32] = "";

    for (uint32_t i = 0; i < 3; i++) {
        snprintf(path, sizeof(path), "%s.%s", stops_get()->base, ENDS[i]);
        (void)!os_path_remove(path);
    }
}
