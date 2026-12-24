/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

bool save_is_set(uint32_t count)
{
    return (count > 0 && count <= SAVE_SET_MOST);
}
