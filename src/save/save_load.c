/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "save.h"

static int check_ids(save_load_t *l)
{
    uint64_t id;

    for (uint32_t i = 0; i < l->entity_count; i++) {
        memcpy(&id, l->in.bytes + l->ids_at + (size_t)i * sizeof(id),
            sizeof(id));
        l->map[i] = id;
        if (!id || (i && id <= l->map[i - 1]))
            return (save_fail(l, "the ids of the save are not in order"));
    }
    return (0);
}

int save_spawn(save_load_t *l)
{
    bool keep = l->c->ids == SAVE_KEEP_IDS;

    if (l->entity_count)
        l->r->entities = l->t->spawn(l->t->ud, l->map, l->entity_count,
            keep);
    if (l->r->entities < l->entity_count)
        return (save_fail(l, "the target made %u of the %u entities",
            l->r->entities, l->entity_count));
    return (0);
}

static int take_memory(save_load_t *l)
{
    if (!l->map) {
        l->map = calloc((size_t)l->entity_count + 1, sizeof(*l->map));
        l->used = calloc((size_t)l->c->loss_count + 1, sizeof(*l->used));
        l->texts = calloc((size_t)l->text_most + 1, sizeof(*l->texts));
        l->old = calloc((size_t)l->old_most + 1, 1);
    } else {
        l->value = calloc((size_t)l->value_most + 1, 1);
        l->refs = calloc((size_t)l->ref_most + 1, sizeof(*l->refs));
    }
    if (!l->map || !l->used || !l->texts || !l->old)
        return (save_fail(l, "no memory"));
    if (l->value && !l->refs)
        return (save_fail(l, "no memory"));
    if (l->value_most && !l->value)
        return (save_fail(l, "no memory"));
    return (0);
}

static int run(save_load_t *l)
{
    if (save_read_head(l) || save_read_types(l) || take_memory(l))
        return (1);
    if (save_walk(l, false) || save_find(l) || take_memory(l))
        return (1);
    if (save_carry(l) || check_ids(l) || save_spawn(l))
        return (1);
    l->r->types = l->type_count;
    if (save_walk(l, true))
        return (1);
    if (!l->t->finish(l->t->ud))
        return (save_fail(l, "the target refused the end of the load"));
    return (0);
}

int save_load(const save_target_t *t, const save_load_config_t *c,
    save_result_t *r)
{
    save_load_t l = { .in = { c->bytes, c->len, 0, false }, .t = t, .c = c,
        .r = r };
    int failed;

    *r = (save_result_t){};
    if (c->ids != SAVE_KEEP_IDS && c->ids != SAVE_NEW_IDS)
        return (save_fail(&l, "ids is %u: SAVE_KEEP_IDS or SAVE_NEW_IDS",
            c->ids));
    failed = run(&l);
    free(l.types);
    free(l.sets);
    free(l.arena);
    free(l.texts);
    free(l.map);
    free(l.used);
    free(l.old);
    free(l.value);
    free(l.refs);
    return (failed);
}
