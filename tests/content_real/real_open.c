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

char *real_read(os_folder_t *folder, const char *name, size_t *len)
{
    return (os_folder_read_file(folder, name, len));
}

void real_close(os_folder_t *folder)
{
    os_folder_close(folder);
}

int real_entry(const char *path)
{
    return (os_path_entry(path));
}
