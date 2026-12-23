/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules_save.h"

uint64_t rule_next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

const char *seed_roundtrip(uint64_t x, bool mutant)
{
    static test_t t;
    static save_result_t r;
    const char *fault;
    bool keep = rule_next(&x) & 1;

    rule_make_world(&t.from, &x);
    t.len = rule_write(&t.from, t.bytes, &fault);
    if (fault)
        return (fault);
    t.into = (world_t){};
    (void)world_shape(&t.into, "lists");
    t.c = (save_load_config_t){ .bytes = t.bytes, .len = t.len,
        .ids = keep ? SAVE_KEEP_IDS : SAVE_NEW_IDS };
    if (rule_load(&t.into, &t.c, &r))
        return (r.why[0] ? r.why : "the load refuses");
    if (mutant)
        t.from.rows[3][0].cell[rule_next(&x) % 16] ^= 1;
    return (rule_same(&t.from, &t.into, keep));
}

static const char *only_fault(const world_t *into, const save_result_t *r,
    uint64_t pick)
{
    const char *fault = r->entities == 1 ? nullptr
        : "the save holds another id";
    uint32_t type;
    uint32_t i;

    for (uint32_t k = 0; !fault && k < into->type_count * WORLD_ROWS; k++) {
        type = k / WORLD_ROWS;
        i = k % WORLD_ROWS;
        if (i < into->counts[type] && into->rows[type][i].id != pick)
            fault = "the save holds an id that is not chosen or a singleton";
    }
    return (fault);
}

const char *seed_only(uint64_t x, bool mutant)
{
    static test_t t;
    static save_result_t r;
    save_source_t s;
    uint64_t pick = rule_next(&x) & 1 ? 9 : 12;

    rule_make_world(&t.from, &x);
    s = world_get_source(&t.from);
    t.only[0] = pick;
    s.only = mutant ? nullptr : t.only;
    s.only_count = mutant ? 0 : 1;
    t.len = save_write(&s, t.bytes, SAVE_ROOM);
    if (!t.len)
        return ("a save of chosen ids gives a size of 0");
    t.into = (world_t){};
    (void)world_shape(&t.into, "lists");
    t.c = (save_load_config_t){ .bytes = t.bytes, .len = t.len,
        .ids = SAVE_KEEP_IDS };
    if (rule_load(&t.into, &t.c, &r))
        return (r.why);
    return (only_fault(&t.into, &r, pick));
}
