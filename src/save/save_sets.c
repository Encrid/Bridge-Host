/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "save.h"

static bool measure(save_load_t *l)
{
    save_in_t *in = &l->in;
    uint32_t count = 0;
    uint32_t len = 0;

    for (uint32_t i = 0; i < l->type_count && !in->bad; i++) {
        count = save_get_u32(in);
        if (!count || count > (in->len - in->at) / 4)
            in->bad = true;
        l->set_count += in->bad ? 0 : count;
        for (uint32_t k = 0; k < count && !in->bad; k++) {
            len = save_get_u32(in);
            save_get(in, len);
            l->arena_size += ((size_t)len + 7) & ~(size_t)7;
        }
    }
    return (!in->bad);
}

static int take_type(save_load_t *l, save_type_in_t *t)
{
    const bridge_description_t *d = t->type.described[0].at;
    save_seen_t seen = { .steps = l->steps };

    t->text_count = SAVE_NONE;
    if (save_check_type(&t->type))
        t->text_count = save_list_fields(&t->type, nullptr, &seen,
            SAVE_LISTS);
    l->steps = seen.steps;
    if (t->text_count == SAVE_NONE)
        return (save_fail(l, "type %u of the save has a bad description",
            (uint32_t)(t - l->types)));
    *t = (save_type_in_t){ t->type, (const char *)d + d->declaration.name,
        d->declaration.name_len, d->declaration.storage, d->declaration.size,
        t->text_count, 0, 0, SAVE_NONE, 0, 0, 0, 0, 0 };
    if (t->type.described_count > l->set_most)
        l->set_most = t->type.described_count;
    if (t->text_count > l->text_most)
        l->text_most = t->text_count;
    l->old_most = save_most_size(&t->type, l->old_most);
    return (0);
}

static int copy_type(save_load_t *l, save_type_in_t *t, size_t *set,
    size_t *at)
{
    save_in_t *in = &l->in;
    uint32_t count = save_get_u32(in);
    uint32_t len = 0;

    t->type = (save_type_t){ l->sets + *set, count, 0 };
    for (uint32_t k = 0; k < count; k++) {
        len = save_get_u32(in);
        memcpy(l->arena + *at, save_get(in, len), len);
        l->sets[(*set)++] = (bridge_buffer_t){ l->arena + *at, len };
        *at += ((size_t)len + 7) & ~(size_t)7;
    }
    return (take_type(l, t));
}

int save_read_types(save_load_t *l)
{
    size_t set = 0;
    size_t at = 0;
    int failed = 0;

    l->types_at = l->in.at;
    if (l->type_count > (l->in.len - l->in.at) / 8 || !measure(l))
        l->in.bad = true;
    l->ids_at = l->in.at;
    if (!save_get(&l->in, (size_t)l->entity_count * sizeof(uint64_t)))
        return (save_fail(l, "the save ends inside its types"));
    l->columns_at = l->in.at;
    l->types = calloc((size_t)l->type_count + 1, sizeof(*l->types));
    l->sets = calloc(l->set_count + 1, sizeof(*l->sets));
    l->arena = malloc(l->arena_size + 8);
    if (!l->types || !l->sets || !l->arena)
        return (save_fail(l, "no memory"));
    l->in.at = l->types_at;
    for (uint32_t i = 0; i < l->type_count && !failed; i++)
        failed = copy_type(l, &l->types[i], &set, &at);
    return (failed);
}
