/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static bool take_type(save_world_t *w, uint32_t index)
{
    const bridge_description_t *d = save_describe(w, nullptr, index);
    save_flat_t fl = { w, 0, d ? d->declaration.size : 0, 0, 0, "", "" };
    char name[SAVE_NAME_MOST + 1] = "";
    uint32_t first = w->field_count;
    bool good = d && save_copy_text(d, d->declaration.name,
        d->declaration.name_len, name);

    if (d && !good)
        save_world_fail(w, SAVE_BAD);
    good = good && save_flatten(&fl, d);
    if (good && w->types)
        w->types[index] = (save_type_t){ save_keep(w, name), w->fields + first,
            d->declaration.kind, d->declaration.storage, d->declaration.size,
            w->field_count - first };
    else if (good)
        save_keep(w, name);
    free((void *)d);
    return (good);
}

static bool walk_types(save_world_t *w)
{
    bool good = true;

    w->field_count = 0;
    w->name_used = 0;
    for (uint32_t i = 0; good && i < w->type_count; i++)
        good = take_type(w, i);
    if (good && w->over)
        return (save_world_fail(w, "the source changed while it was read"));
    return (good);
}

bool save_take_types(save_world_t *w)
{
    int count = w->r.count_types(w->r.ud);

    if (count < 0)
        return (save_world_fail(w,
            "the source refused the count of the types"));
    w->type_count = (uint32_t)count;
    if (!walk_types(w))
        return (false);
    w->types = calloc((size_t)count + 1, sizeof(*w->types));
    w->fields = calloc((size_t)w->field_count + 1, sizeof(*w->fields));
    w->names = malloc(w->name_used + 1);
    w->field_most = w->field_count;
    w->name_most = w->name_used;
    if (!w->types || !w->fields || !w->names)
        return (save_world_fail(w, "no memory"));
    return (walk_types(w));
}
