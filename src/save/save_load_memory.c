/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static bool take_tail(save_load_t *l)
{
    l->value_room = (size_t)l->value_most + 1;
    l->value = calloc(l->value_room, 1);
    l->refs = calloc((size_t)l->ref_most + 1, sizeof(*l->refs));
    l->heads = calloc((size_t)l->head_most * SAVE_HEAD_WORDS + 1,
        sizeof(*l->heads));
    l->from = calloc((size_t)l->head_most + 1, sizeof(*l->from));
    l->found = calloc((size_t)l->text_most + 1, sizeof(*l->found));
    l->was = calloc((size_t)l->set_most + 1, sizeof(*l->was));
    return (l->value && l->refs && l->heads && l->from && l->found
        && l->was);
}

int save_take_memory(save_load_t *l)
{
    if (!l->map) {
        l->map = calloc((size_t)l->entity_count + 1, sizeof(*l->map));
        l->used = calloc((size_t)l->c->loss_count + 1, sizeof(*l->used));
        l->texts = calloc((size_t)l->text_most * SAVE_HEAD_WORDS + 1,
            sizeof(*l->texts));
        l->old = calloc((size_t)l->old_most + 1, 1);
    } else if (!take_tail(l))
        return (save_fail(l, "no memory"));
    if (!l->map || !l->used || !l->texts || !l->old)
        return (save_fail(l, "no memory"));
    return (0);
}

void save_free_load(save_load_t *l)
{
    free(l->types);
    free(l->sets);
    free(l->arena);
    free(l->texts);
    free(l->map);
    free(l->used);
    free(l->old);
    free(l->value);
    free(l->refs);
    free(l->heads);
    free(l->from);
    free(l->found);
    free(l->was);
}
