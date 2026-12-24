/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef REAL_H
    #define REAL_H

    #include "os.h"

os_folder_t *real_open(const char *path);

int real_entry(const char *path);

#endif
