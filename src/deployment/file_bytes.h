/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_FILE_BYTES_H
    #define BRIDGE_HOST_FILE_BYTES_H

    #include <stddef.h>
    #include <stdint.h>
    #include <stdio.h>

    #include "os.h"

[[nodiscard]] os_folder_t *open_folder_of(const char *path, const char **name);

[[nodiscard]] char *read_whole(const char *path, size_t *len);

[[nodiscard]] long file_measure(FILE *f);

uint64_t hash_bytes(const char *bytes, size_t len);

#endif
