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

static void put_value(const save_plan_t *p, uint32_t type,
    const save_row_t *row, save_out_t *out)
{
    const save_source_t *s = p->s;
    const bridge_description_t *d = s->get_type(s->ud, type)->described[0].at;
    const uint32_t *head = p->texts + 1;
    const void *items = nullptr;
    uint32_t count;

    save_put(out, row->value, d->declaration.size);
    for (uint32_t i = 0; i < p->texts[0]; i++, head += SAVE_HEAD_WORDS) {
        count = s->get_list(s->ud, (bridge_list_ref_t){ row->id, type,
            head[0] }, &items);
        save_put_u32(out, count);
        save_put(out, items, (size_t)count * head[1]);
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
    save_seen_t seen = {};

    p->texts[0] = save_list_fields(t, p->texts + 1, &seen, SAVE_LISTS);
    save_put_u32(out, kept);
    for (uint32_t i = 0; i < kept; i++) {
        row = s->get_row(s->ud, type, pairs[i].row);
        on = row.on;
        save_put_u32(out, save_get_place(p, pairs[i].id));
        if (d->declaration.storage == BRIDGE_TOGGLE)
            save_put(out, &on, sizeof(on));
        put_value(p, type, &row, out);
    }
}
