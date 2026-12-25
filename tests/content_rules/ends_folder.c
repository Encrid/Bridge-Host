/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

static bool make_folder(uint32_t i)
{
    ends_t *g = ends_get();
    char path[ENDS_PATH + 16] = "";

    if (!g->away[i] || ends_pick(2) || (i == FOLDER_SUB && g->away[0]))
        return (true);
    ends_folder_path(path, i);
    g->away[i] = false;
    g->reach[REACH_AWAY]++;
    return (!os_folder_make(path));
}

static bool remove_folder(uint32_t i)
{
    ends_t *g = ends_get();
    char path[ENDS_PATH + 16] = "";
    bool empty = !g->away[i] && ends_pick(2)
        && (i != FOLDER_MODS || g->away[FOLDER_SUB]);

    for (uint32_t k = 0; k < ENDS_FILES; k++)
        empty = empty && !(g->files[k].there && ends_folder_of(k) == i);
    if (!empty)
        return (true);
    g->away[i] = true;
    if (i == FOLDER_SUB)
        return (g->ghost = true);
    ends_folder_path(path, i);
    return (ends_end_ghost() && !os_path_remove(path));
}

bool ends_make_folders(void)
{
    bool good = ends_end_ghost();

    for (uint32_t i = 0; i < ENDS_FOLDERS; i++)
        good = make_folder(i) && good;
    return (good);
}

bool ends_remove_folders(void)
{
    bool good = true;

    for (uint32_t i = ENDS_FOLDERS; i > 0; i--)
        good = remove_folder(i - 1) && good;
    return (good);
}

void ends_meet(void)
{
    ends_t *g = ends_get();
    ends_file_t *f = g->files;
    bool shut = false;

    for (uint32_t i = 0; i < ENDS_FILES; i++, f++) {
        shut = ends_is_shut(i);
        g->reach[REACH_SHUT] += shut && f->there && ends_get_holder(i);
        g->reach[REACH_SUB] += i == ENDS_SUB && shut && f->there
            && g->shut == SHUT_SUB && ends_get_holder(i);
        if (f->unmet && !shut)
            f->went = g->clock;
        f->gave = f->gave && (shut || f->there || ends_get_holder(i));
        f->unmet = shut && !f->there && !f->undone;
        f->told = f->unmet ? 0 : f->told;
    }
}
