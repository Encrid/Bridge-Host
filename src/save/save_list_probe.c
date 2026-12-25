/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

uint32_t save_most_size(const save_type_t *t, uint32_t most)
{
    const bridge_description_t *d = nullptr;

    for (uint32_t i = 0; i < t->described_count; i++) {
        d = t->described[i].at;
        if (d->declaration.size > most)
            most = d->declaration.size;
    }
    return (most);
}

static int probe_item(save_load_t *l, const save_type_in_t *t, uint32_t item)
{
    const bridge_description_t *d = t->type.described[item].at;
    uint32_t count = save_take_was(l, t, item);

    return (save_probe(l, t, &(bridge_relay_t){ l->was, count,
        d->declaration.size, nullptr, { l->value, l->value_room }, {} },
        "the items of a list of "));
}

int save_probe_items(save_load_t *l, const save_type_in_t *t)
{
    save_seen_t seen = {};
    uint32_t count = save_list_fields(&t->type, l->texts, &seen, SAVE_LISTS);
    int failed = 0;

    for (uint32_t i = 0; i < count && !failed; i++)
        if (l->texts[SAVE_HEAD_WORDS * i + 2] != SAVE_NONE)
            failed = probe_item(l, t, l->texts[SAVE_HEAD_WORDS * i + 2]);
    return (failed);
}
