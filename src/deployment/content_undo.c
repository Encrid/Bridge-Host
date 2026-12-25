/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

void content_undo(file_t *f)
{
    free(f->next);
    f->next = nullptr;
    f->mark = hash_bytes(f->of->bytes, f->of->len);
}
