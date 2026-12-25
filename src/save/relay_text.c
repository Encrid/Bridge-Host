/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

bool save_is_cut(int64_t len)
{
    return (len > SAVE_LOST_WHOLE);
}

const char *save_next_loss(const char *text)
{
    if (!strncmp(text, ", '", 3))
        return (text + 2);
    return (*text ? nullptr : text);
}
