/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "real.h"

os_folder_t *real_open(const char *path)
{
    return (os_folder_open(path));
}

void real_close(os_folder_t *folder)
{
    os_folder_close(folder);
}

int real_entry(const char *path)
{
    return (os_path_entry(path));
}
