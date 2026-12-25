/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends_cut.h"

#undef hold_change

void hold_change(content_t *c, file_t *f, handed_t *now)
{
    const uint64_t changed_at = c->changed_at;

    if (!now && ends_is_cut("lost"))
        return;
    ends_hold_change(c, f, now);
    if (ends_is_cut("settle"))
        c->changed_at = changed_at;
}
