/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "ends.h"
#include "real.h"

enum ends_folder ends_folder_of(uint32_t file)
{
    if (file >= ENDS_SOLO)
        return (FOLDER_SOLO);
    return (file == ENDS_SUB ? FOLDER_SUB : FOLDER_MODS);
}

bool ends_is_shut(uint32_t file)
{
    const ends_t *g = ends_get();

    if (file >= ENDS_SOLO || g->away[FOLDER_MODS])
        return (false);
    return (g->shut == SHUT_MODS || (g->shut == SHUT_SUB
        && file == ENDS_SUB && !g->away[FOLDER_SUB]));
}

os_folder_t *ends_open(const char *path)
{
    const ends_t *g = ends_get();
    const bool sub = strstr(path, "/sub");

    ends_get()->reach[REACH_GHOST] += g->ghost && ends_get_holder(ENDS_SUB)
        && !strcmp(path + strlen(path) - 4, "/sub");
    if (sub && !ends_end_ghost())
        ends_fail("a folder does not go");
    if (strstr(path, ".mods") && (g->shut == SHUT_MODS
        || (g->shut == SHUT_SUB && sub)))
        return (nullptr);
    return (real_open(path));
}

int ends_entry(const char *path)
{
    const ends_t *g = ends_get();
    const int entry = real_entry(path);

    if (g->late)
        return (0);
    return (entry && g->error ? -1 : entry);
}

bool ends_is_blind(void)
{
    const ends_t *g = ends_get();

    return (g->shut == SHUT_SUB && !ends_get_holder(ENDS_SUB));
}
