/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static int compare_pairs(const void *a, const void *b)
{
    uint64_t x = ((const save_pair_t *)a)->id;
    uint64_t y = ((const save_pair_t *)b)->id;

    return ((x > y) - (x < y));
}

static void put_value(const save_plan_t *p, const bridge_description_t *d,
    const uint8_t *value, save_out_t *out)
{
    const save_source_t *s = p->s;
    const char *text = nullptr;
    uint32_t len;

    save_put(out, value, d->declaration.size);
    for (uint32_t i = 0; i < p->texts[0]; i++) {
        len = s->get_text(s->ud, value + p->texts[i + 1], &text);
        save_put_u32(out, len);
        save_put(out, text, len);
    }
}

static uint32_t take_pairs(const save_source_t *s, uint32_t type,
    save_pair_t *pairs)
{
    uint32_t rows = s->count_rows(s->ud, type);
    uint32_t kept = 0;
    save_row_t row;

    for (uint32_t r = 0; r < rows; r++) {
        row = s->get_row(s->ud, type, r);
        if (save_is_wanted(s, row.id))
            pairs[kept++] = (save_pair_t){ row.id, r, 0 };
    }
    qsort(pairs, kept, sizeof(*pairs), compare_pairs);
    return (kept);
}

void save_put_column(const save_plan_t *p, uint32_t type, save_out_t *out)
{
    const save_source_t *s = p->s;
    const save_type_t *t = s->get_type(s->ud, type);
    const bridge_description_t *d = t->described[0].at;
    save_pair_t *pairs = p->pairs;
    uint32_t kept = take_pairs(s, type, pairs);
    save_row_t row;
    uint8_t on = 0;
    bool deep = false;

    p->texts[0] = save_list_fields(t, p->texts + 1, &deep, SAVE_TEXTS);
    save_put_u32(out, kept);
    for (uint32_t i = 0; i < kept; i++) {
        row = s->get_row(s->ud, type, pairs[i].row);
        on = row.on;
        save_put_u32(out, save_get_place(p, pairs[i].id));
        if (d->declaration.storage == BRIDGE_TOGGLE)
            save_put(out, &on, sizeof(on));
        put_value(p, d, row.value, out);
    }
}
