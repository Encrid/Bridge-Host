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

reach_t *rule_reach(void)
{
    static reach_t reach;

    return (&reach);
}

static void roundtrip_reach(const world_t *w, bool keep)
{
    reach_t *reach = rule_reach();

    reach->counts[keep ? 0 : 1]++;
    reach->counts[w->rows[0][0].on ? 2 : 3]++;
    reach->counts[w->rows[0][1].on ? 2 : 3]++;
}

const char *seed_roundtrip(uint64_t x, bool mutant)
{
    static test_t t;
    static save_result_t r;
    const char *fault;
    bool keep = rule_next(&x) & 1;

    keep = rule_reach()->index < 2 ? rule_reach()->index == 0 : keep;
    rule_make_world(&t.from, &x);
    roundtrip_reach(&t.from, keep);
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
