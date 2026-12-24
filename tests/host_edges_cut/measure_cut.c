/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "file_bytes.h"

long file_measure(FILE *f)
{
    long size = 0;

    if (!fseek(f, 0, SEEK_END))
        size = ftell(f);
    if (size <= 0 || fseek(f, 0, SEEK_SET))
        return (0);
    return (size);
}
