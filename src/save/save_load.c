/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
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

static int run(save_load_t *l)
{
    if (save_read_head(l) || save_read_types(l) || save_take_memory(l))
        return (1);
    if (save_walk(l, false) || save_find(l) || save_take_memory(l))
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
    save_free_load(&l);
    return (failed);
}
