/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

static bool check_row(save_world_t *w, const save_type_t *t,
    const save_row_t *row)
{
    const char *bytes = nullptr;
    bridge_text_t text = {};

    for (uint32_t i = 0; i < t->field_count; i++) {
        if (t->fields[i].kind != BRIDGE_FIELD_TEXT)
            continue;
        memcpy(&text, (const uint8_t *)row->value + t->fields[i].offset,
            sizeof(text));
        if (w->r.read_text(w->r.ud, text.at, text.len, &bytes) != 1)
            return (save_world_fail(w,
                "a text lies outside the arena, or the source refused it"));
    }
    return (true);
}

bool save_check_texts(save_world_t *w)
{
    bool good = true;

    for (uint32_t i = 0; good && i < w->type_count; i++)
        for (uint32_t r = 0; good && r < w->counts[i]; r++)
            good = check_row(w, &w->types[i], &w->rows[w->first[i] + r]);
    return (good);
}

uint32_t save_world_get_text(void *ud, const void *cell, const char **text)
{
    save_world_t *w = ud;
    bridge_text_t t = {};

    memcpy(&t, cell, sizeof(t));
    w->r.read_text(w->r.ud, t.at, t.len, text);
    return (t.len);
}
