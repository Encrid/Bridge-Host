/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends_cut.h"

void content_undo(file_t *f)
{
    free(f->next);
    f->next = nullptr;
    if (!ends_is_cut("undo"))
        f->mark = hash_bytes(f->of->bytes, f->of->len);
}
