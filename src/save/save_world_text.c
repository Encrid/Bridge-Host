/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

static bool check_row(save_world_t *w, uint32_t type, uint32_t count,
    const save_row_t *row)
{
    const void *items = nullptr;
    bridge_list_ref_t ref = { row->id, type, 0 };

    for (uint32_t i = 0; i < count; i++) {
        ref.field = w->texts[SAVE_HEAD_WORDS * i];
        if (w->r.read_list(w->r.ud, ref, &items, nullptr) < 0)
            return (save_world_fail(w,
                "the source refused a list or a text of a row"));
    }
    return (true);
}

bool save_check_texts(save_world_t *w)
{
    uint32_t count = 0;
    bool good = true;
    save_seen_t seen = {};

    for (uint32_t i = 0; good && i < w->type_count; i++) {
        count = save_list_fields(&w->types[i], w->texts, &seen,
            SAVE_LISTS);
        for (uint32_t r = 0; good && r < w->counts[i]; r++)
            good = check_row(w, i, count, &w->rows[w->first[i] + r]);
    }
    return (good);
}

uint32_t save_world_get_list(void *ud, bridge_list_ref_t ref,
    const void **items)
{
    save_world_t *w = ud;
    int64_t count = w->r.read_list(w->r.ud, ref, items, nullptr);

    return (count < 0 ? 0 : (uint32_t)count);
}
