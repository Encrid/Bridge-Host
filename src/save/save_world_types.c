/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static bool check_texts(save_world_t *w)
{
    uint32_t count = 0;
    save_seen_t seen = {};

    for (uint32_t i = 0; i < w->type_count; i++) {
        count = save_list_fields(&w->types[i], nullptr, &seen,
            SAVE_LISTS);
        if (seen.deep)
            return (save_world_fail(w, "a type nests more than 8 types deep"));
        if (count == SAVE_NONE)
            return (save_world_fail(w, SAVE_BAD));
        if (count > w->text_most)
            w->text_most = count;
    }
    w->texts = calloc((size_t)w->text_most * SAVE_HEAD_WORDS + 1,
        sizeof(*w->texts));
    if (!w->texts)
        return (save_world_fail(w, "no memory"));
    return (true);
}

bool save_take_types(save_world_t *w)
{
    int count = w->r.count_types(w->r.ud);
    bool good = true;

    if (count < 0)
        return (save_world_fail(w,
            "the source refused the count of the types"));
    w->type_count = (uint32_t)count;
    w->described = calloc((size_t)count + 1, sizeof(*w->described));
    w->marks = calloc((size_t)count * 2 + 1, sizeof(*w->marks));
    if (!w->described || !w->marks)
        return (save_world_fail(w, "no memory"));
    for (uint32_t i = 0; good && i < w->type_count; i++)
        good = save_describe(w, i);
    return (good && save_take_sets(w) && check_texts(w));
}
