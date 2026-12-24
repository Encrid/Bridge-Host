/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "ends.h"
#include "real.h"

bool ends_is_away(uint32_t file)
{
    return (ends_get()->away[file >= ENDS_SOLO]);
}

bool ends_make_folders(void)
{
    ends_t *g = ends_get();
    const char *const names[ENDS_FOLDERS] = { g->folder, g->solo };
    bool good = true;

    for (uint32_t i = 0; i < ENDS_FOLDERS; i++) {
        if (!g->away[i] || ends_pick(2))
            continue;
        g->away[i] = false;
        g->reach[REACH_AWAY]++;
        good = good && !os_folder_make(names[i]);
    }
    return (good);
}

bool ends_remove_folders(void)
{
    ends_t *g = ends_get();
    const char *const names[ENDS_FOLDERS] = { g->folder, g->solo };
    bool good = true;
    bool empty = false;

    for (uint32_t i = 0; i < ENDS_FOLDERS; i++) {
        empty = !g->away[i] && ends_pick(2);
        for (uint32_t k = 0; k < ENDS_FILES; k++)
            empty = empty && !(g->files[k].there && (k >= ENDS_SOLO) == i);
        if (!empty)
            continue;
        g->away[i] = true;
        good = good && !os_path_remove(names[i]);
    }
    return (good);
}

void ends_meet(void)
{
    ends_t *g = ends_get();
    ends_file_t *f = g->files;
    bool shut = false;

    for (uint32_t i = 0; i < ENDS_FILES; i++, f++) {
        shut = g->shut && !g->away[0] && i < ENDS_SOLO;
        g->reach[REACH_SHUT] += shut && f->there && ends_get_holder(i);
        if (f->unmet && !shut)
            f->went = g->clock;
        f->gave = f->gave && (shut || f->there || ends_get_holder(i));
        f->unmet = shut && !f->there;
        if (!f->unmet)
            continue;
        f->told = 0;
        f->came = ++g->now;
    }
}

os_folder_t *ends_open(const char *path)
{
    return (ends_get()->shut && strstr(path, ".mods") ? nullptr
        : real_open(path));
}
