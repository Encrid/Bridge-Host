/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

static int find_world(save_load_t *l, save_type_in_t *t)
{
    const save_type_t *w = nullptr;
    const bridge_description_t *d = nullptr;

    t->world = l->t->find_type(l->t->ud, t->name, t->name_len);
    if (t->world == SAVE_NONE)
        return (save_take_loss(l, t->name, t->name_len));
    w = l->t->get_type(l->t->ud, t->world);
    if (w && save_check_type(w))
        d = w->described[0].at;
    if (!d)
        return (save_fail(l, "the target gave a bad description of %.*s",
            (int)t->name_len, t->name));
    t->world_size = d->declaration.size;
    t->world_storage = d->declaration.storage;
    l->value_most = save_most_size(w, l->value_most);
    if (t->storage == BRIDGE_TOGGLE && t->world_storage != BRIDGE_TOGGLE
        && t->off)
        return (save_take_loss(l, t->name, t->name_len));
    return (0);
}

int save_probe(save_load_t *l, const save_type_in_t *t, bridge_relay_t *r,
    const char *what)
{
    char lost[SAVE_LOST_MOST] = "";
    int64_t len = 0;

    r->bytes = l->old;
    r->lost = (bridge_buffer_t){ lost, sizeof(lost) };
    memset(l->old, 0, r->len);
    len = l->t->relay(l->t->ud, r);
    if (len < 0)
        return (save_fail(l, "%s%.*s %s not carry to the layout of the "
            "world", what, (int)t->name_len, t->name, *what ? "do" : "does"));
    if (len >= SAVE_LOST_MOST)
        return (save_fail(l, "the losses of %.*s pass %u bytes of text",
            (int)t->name_len, t->name, SAVE_LOST_MOST - 1));
    return (len ? save_take_losses(l, t, lost) : 0);
}

int save_find(save_load_t *l)
{
    int failed = 0;

    for (uint32_t i = 0; i < l->type_count && !failed; i++)
        if (l->types[i].rows)
            failed = find_world(l, &l->types[i]);
    for (uint32_t i = 0; i < l->type_count && !failed; i++)
        if (l->types[i].rows && l->types[i].world != SAVE_NONE)
            failed = save_count_refs(l, &l->types[i])
                || save_count_heads(l, &l->types[i]);
    return (failed);
}

int save_carry(save_load_t *l)
{
    const save_type_in_t *t = l->types;
    int failed = 0;

    for (uint32_t i = 0; i < l->type_count && !failed; i++, t++)
        if (t->rows && t->world != SAVE_NONE)
            failed = save_probe(l, t, &(bridge_relay_t){ t->type.described,
                t->type.described_count, t->size, nullptr,
                { l->value, t->world_size }, {} }, "")
                || save_probe_items(l, t);
    for (uint32_t k = 0; k < l->c->loss_count && !failed; k++)
        if (!l->used[k])
            failed = save_fail(l, "the list names %s, which the load does "
                "not lose", l->c->losses[k]);
    return (failed);
}
