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

    if (!len)
        return (name);
    name[len - 1] = 0;
    if (os_folder_set(len == 1 ? "/" : name))
        return (nullptr);
    return (name + len);
}
