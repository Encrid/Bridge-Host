/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "fill.h"

static bool put_cell(const save_target_t *t, uint64_t id, const char *name,
    int32_t n)
{
    uint32_t type = t->find_type(t->ud, name, (uint32_t)strlen(name));

    return (t->attach(t->ud, id, type, (save_bytes_t){ &n, sizeof(n) }));
}

bool bridge_save_fill_cells(const save_target_t *t, const uint64_t *ids)
{
    if (t->find_type(t->ud, "save:pin_t", 10) == SAVE_NONE)
        return (true);
    return (put_cell(t, ids[0], "save:pin_t", 3)
        && put_cell(t, ids[1], "save:slot_t", 4)
        && put_cell(t, 0, "save:tick_t", 5));
}
