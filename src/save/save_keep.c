/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

const char *save_keep(save_world_t *w, const char *text)
{
    size_t len = strlen(text) + 1;
    char *at = w->names ? w->names + w->name_used : nullptr;

    w->over = w->over || (at && len > w->name_most - w->name_used);
    if (w->over)
        return (nullptr);
    if (at)
        memcpy(at, text, len);
    w->name_used += len;
    return (at);
}

void save_put_field(save_world_t *w, const save_field_t *f, const char *path,
    const char *type)
{
    const char *kept = save_keep(w, path);
    const char *named = type ? save_keep(w, type) : nullptr;

    w->over = w->over || (w->fields && w->field_count == w->field_most);
    if (w->over)
        return;
    if (w->fields)
        w->fields[w->field_count] = (save_field_t){ kept, named, f->offset,
            f->count, f->kind, f->width };
    w->field_count++;
}
