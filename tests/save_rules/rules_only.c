/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_save.h"

static const uint64_t IDS[] = { 5, 9, 12 };

static uint32_t take_ids(uint64_t *only, uint32_t mask)
{
    uint32_t count = 0;

    for (uint32_t k = 0; k < 3; k++)
        if (mask >> k & 1)
            only[count++] = IDS[k];
    return (count);
}

static bool is_wanted(const uint64_t *only, uint32_t count, uint64_t id)
{
    bool wanted = false;

    for (uint32_t k = 0; k < count; k++)
        wanted |= only[k] == id;
    return (wanted);
}

static uint32_t keep_rows(world_row_t *rows, uint32_t held,
    const uint64_t *only, uint32_t count)
{
    uint32_t kept = 0;

    for (uint32_t r = 0; r < held; r++)
        if (is_wanted(only, count, rows[r].id))
            memmove(&rows[kept++], &rows[r], sizeof(*rows));
    return (kept);
}

static void only_save(test_t *t, uint64_t *x, uint32_t count, bool mutant)
{
    save_source_t s;

    rule_make_world(&t->from, x);
    s = world_get_source(&t->from);
    s.only = mutant ? nullptr : t->only;
    s.only_count = mutant ? 0 : count;
    t->into = (world_t){};
    (void)world_shape(&t->into, "lists");
    t->len = save_write(&s, t->bytes, SAVE_ROOM);
    t->c = (save_load_config_t){ .bytes = t->bytes, .len = t->len,
        .ids = SAVE_KEEP_IDS };
}

const char *seed_only(uint64_t x, bool mutant)
{
    static test_t t;
    static save_result_t r;
    reach_t *reach = rule_reach();
    uint32_t drawn = 1 + (uint32_t)(rule_next(&x) % 7);
    uint32_t count = take_ids(t.only, reach->index < 3
        ? (2U << reach->index) - 1 : drawn);

    reach->counts[count - 1]++;
    only_save(&t, &x, count, mutant);
    if (!t.len)
        return ("a save of chosen ids gives a size of 0");
    if (rule_load(&t.into, &t.c, &r))
        return (r.why);
    if (r.entities != count)
        return ("the save holds another id");
    for (uint32_t type = 0; type < t.from.type_count; type++)
        t.from.counts[type] = keep_rows(t.from.rows[type],
            t.from.counts[type], t.only, count);
    return (rule_same(&t.from, &t.into, true));
}
