/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "os.h"
#include "stops_rules.h"

static void get_path(uint32_t name, char *path, size_t room)
{
    snprintf(path, room, "%s/%s%s", stops_get()->folder,
        name ? "ab" : "a", LIBRARY_SUFFIX);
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
