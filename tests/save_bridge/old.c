/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "bridge.h"

bool bridge_save_read(bridge_save_t *b, const char *path)
{
    FILE *f = fopen(path, "rb");

    b->len = f ? fread(b->bytes, 1, BRIDGE_SAVE_ROOM, f) : 0;
    if (f)
        fclose(f);
    printf("read: %zu bytes\n", b->len);
    return (b->len > 0);
}
