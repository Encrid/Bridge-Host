/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

static void mark(save_load_t *l, const uint32_t *head, uint32_t i,
    save_items_t found)
{
    bridge_items_t h = { i + 1, found.count };

    l->found[i] = found;
    memcpy(l->old + head[0], &h, sizeof(h));
}

bool save_read_lists(save_load_t *l, const save_type_in_t *t, bool write)
{
    const uint32_t *head = l->texts;
    uint32_t count = 0;
    const uint8_t *items = nullptr;

    for (uint32_t i = 0; i < t->text_count && !l->in.bad; i++) {
        count = save_get_u32(&l->in);
        items = save_get(&l->in, (size_t)count * head[1]);
        if (items && write)
            mark(l, head, i, (save_items_t){ items, count, 0 });
        head += SAVE_HEAD_WORDS;
    }
    return (!l->in.bad);
}

int save_count_heads(save_load_t *l, save_type_in_t *t)
{
    const save_type_t *w = l->t->get_type(l->t->ud, t->world);
    bool deep = false;

    t->head_count = save_list_fields(w, nullptr, &deep, SAVE_LISTS);
    if (t->head_count == SAVE_NONE)
        return (save_fail(l, "the target gave a bad description of %.*s",
            (int)t->name_len, t->name));
    if (t->head_count > l->head_most)
        l->head_most = t->head_count;
    return (0);
}

void save_take_heads(save_load_t *l, const save_type_in_t *t)
{
    const save_type_t *w = l->t->get_type(l->t->ud, t->world);
    bool deep = false;

    save_list_fields(w, l->heads, &deep, SAVE_LISTS);
}
