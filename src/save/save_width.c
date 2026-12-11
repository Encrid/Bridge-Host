/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

static const uint8_t WIDTHS[SAVE_KINDS] = {
    0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 4, 4, 0, 0
};

static bool is_declared(enum bridge_field_kind kind)
{
    return (kind == BRIDGE_FIELD_ENUM || kind == BRIDGE_FIELD_BITMASK);
}

uint32_t save_get_width(const save_field_t *f)
{
    if (is_declared(f->kind) && f->width)
        return (f->width);
    return (WIDTHS[f->kind]);
}

int save_check_width(save_load_t *l, const save_type_in_t *t,
    const save_field_t *wf, const save_field_in_t *f)
{
    if (save_get_width(wf) == f->width)
        return (0);
    return (save_fail(l, "%.*s.%.*s: width %u in the save, width %u in the "
        "world", (int)t->name_len, t->name, (int)f->path_len, f->path,
        f->width, save_get_width(wf)));
}

bool save_is_width(enum bridge_field_kind kind, uint32_t width)
{
    if (is_declared(kind))
        return (width == 1 || width == 2 || width == 4);
    return (width == WIDTHS[kind]);
}
