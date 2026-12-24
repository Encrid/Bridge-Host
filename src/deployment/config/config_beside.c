/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "config.h"
#include "os.h"

const char *config_go_beside(char *name)
{
    size_t len = config_folder_size(name);
    char first = name[len];

    if (!len)
        return (name);
    name[len] = 0;
    name[len - 1] = '/';
    if (os_folder_set(name)) {
        name[len - 1] = 0;
        return (nullptr);
    }
    name[len] = first;
    return (name + len);
}
