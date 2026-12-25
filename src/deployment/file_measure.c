/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "file_bytes.h"

long file_measure(FILE *f)
{
    long size = -1;

    if (!fseek(f, 0, SEEK_END))
        size = ftell(f);
    return (size < 0 || fseek(f, 0, SEEK_SET) ? -1 : size);
}
