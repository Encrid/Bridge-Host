/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

bool ends_end_ghost(void)
{
    ends_t *g = ends_get();
    char path[ENDS_PATH + 16] = "";

    if (!g->ghost)
        return (true);
    g->ghost = false;
    ends_folder_path(path, FOLDER_SUB);
    return (!os_path_remove(path));
}
