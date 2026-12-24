/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"

void text_spoil(char *text, uint32_t kind)
{
    char *comma = strchr(text, ',');

    if (kind == 0)
        (void)strcat(text, ",");
    if (kind == 1)
        comma[1] = 'x';
    if (kind == 2)
        memmove(comma, comma + 1, strlen(comma));
    if (kind == 3)
        text[strlen(text) - 1] = 0;
}
