/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "save.h"

uint32_t save_take_was(save_load_t *l, const save_type_in_t *t,
    uint32_t item)
{
    uint32_t count = 1;

    l->was[0] = t->type.described[item];
    for (uint32_t i = 0; i < t->type.described_count; i++)
        if (i != item)
            l->was[count++] = t->type.described[i];
    return (count);
}

static bool relay_items(save_load_t *l, const save_type_in_t *t,
    const uint32_t *saved, const uint32_t *now)
{
    const save_items_t *f = &l->found[(saved - l->texts) / SAVE_HEAD_WORDS];
    uint32_t count = saved[2] == SAVE_NONE ? 0 : save_take_was(l, t, saved[2]);
    bridge_relay_t r = { l->was, count, saved[1], nullptr, {}, {} };
    bool good = saved[2] != SAVE_NONE || saved[1] == now[1];

    for (uint32_t k = 0; good && k < f->count; k++) {
        r.bytes = f->items + (size_t)k * saved[1];
        r.out = (bridge_buffer_t){ l->value + l->tail + (size_t)k * now[1],
            now[1] };
        if (count)
            good = l->t->relay(l->t->ud, &r) >= 0;
        else
            memcpy(r.out.at, r.bytes, now[1]);
    }
    return (good);
}

static bool place(save_load_t *l, const save_type_in_t *t,
    const uint32_t *now, bridge_items_t *h)
{
    uint32_t i = h->at - 1;
    bool good = true;

    if (!h->at || i >= t->text_count || !l->found[i].count) {
        *h = (bridge_items_t){ 0, 0 };
        return (true);
    }
    l->tail = (l->tail + 7) & ~(size_t)7;
    good = relay_items(l, t, l->texts + SAVE_HEAD_WORDS * i, now);
    *h = (bridge_items_t){ (uint32_t)l->tail, l->found[i].count };
    l->tail += (size_t)h->count * now[1];
    return (good);
}

static bool grow(save_load_t *l, const save_type_in_t *t)
{
    const uint32_t *now = l->heads;
    size_t need = t->world_size;
    bridge_items_t h = {};
    uint8_t *value = nullptr;

    for (uint32_t j = 0; j < t->head_count; j++, now += SAVE_HEAD_WORDS) {
        memcpy(&h, l->value + now[0], sizeof(h));
        if (h.at && h.at <= t->text_count)
            need = ((need + 7) & ~(size_t)7)
                + (size_t)l->found[h.at - 1].count * now[1];
    }
    if (need <= l->value_room)
        return (true);
    value = realloc(l->value, need);
    l->value = value ? value : l->value;
    l->value_room = value ? need : l->value_room;
    l->short_of = !value;
    return (value != nullptr);
}

bool save_put_lists(save_load_t *l, const save_type_in_t *t)
{
    const uint32_t *now = l->heads;
    bridge_items_t h = {};
    bool good = grow(l, t);

    l->tail = t->world_size;
    for (uint32_t j = 0; good && j < t->head_count; j++) {
        memcpy(&h, l->value + now[0], sizeof(h));
        good = place(l, t, now, &h);
        memcpy(l->value + now[0], &h, sizeof(h));
        now += SAVE_HEAD_WORDS;
    }
    return (good);
}
