/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_save.h"

static const char *refused_fault(const world_t *into, const world_t *clean,
    const char *why)
{
    if (why && strcmp(why, "the hash of the save differs: it is damaged"))
        return ("a flipped byte is refused for another reason than the hash");
    if (memcmp(into, clean, sizeof(*into)))
        return ("a refused load changes the target");
    return (nullptr);
}

static const char *damage_trial(const test_t *t, const world_t *clean,
    uint64_t *x, bool mutant)
{
    static uint8_t copy[SAVE_ROOM];
    static world_t into;
    static save_result_t r;
    save_load_config_t c = { .bytes = copy, .len = t->len,
        .ids = SAVE_KEEP_IDS };
    bool cut;
    uint32_t at;

    memcpy(copy, t->bytes, t->len);
    cut = rule_reach()->trial < 2 ? !rule_reach()->trial : rule_next(x) & 1;
    rule_reach()->counts[cut ? 0 : 1]++;
    c.len = cut ? rule_next(x) % t->len : t->len;
    at = cut ? 0 : (uint32_t)(rule_next(x) % t->len);
    copy[at] ^= (uint8_t)(cut || mutant ? 0 : 1 + rule_next(x) % 255);
    memcpy(&into, clean, sizeof(into));
    if (!rule_load(&into, &c, &r))
        return ("a damaged save loads");
    return (refused_fault(&into, clean, cut ? nullptr : r.why));
}

static const char *damage_past(const test_t *t, const world_t *clean,
    uint64_t *x)
{
    static uint8_t copy[SAVE_ROOM];
    static world_t loaded;
    static world_t into;
    static save_result_t r;
    static save_result_t again;
    save_load_config_t c = { .bytes = copy, .len = t->len,
        .ids = SAVE_KEEP_IDS };

    memcpy(copy, t->bytes, t->len);
    memcpy(&loaded, clean, sizeof(loaded));
    if (rule_load(&loaded, &c, &r))
        return (r.why);
    rule_spoil(x, copy + t->len, (uint32_t)(SAVE_ROOM - t->len));
    memcpy(&into, clean, sizeof(into));
    rule_reach()->counts[2]++;
    (void)rule_load(&into, &c, &again);
    if (memcmp(&r, &again, sizeof(r))
        || memcmp(&into, &loaded, sizeof(loaded)))
        return ("bytes past len change the result");
    return (nullptr);
}

const char *seed_damage(uint64_t x, bool mutant)
{
    static test_t t;
    static world_t clean;
    const char *fault;

    rule_make_world(&t.from, &x);
    t.len = rule_write(&t.from, t.bytes, &fault);
    if (fault)
        return (fault);
    clean = (world_t){};
    (void)world_shape(&clean, "lists");
    for (int i = 0; !fault && i < RULE_TRIALS; i++) {
        rule_reach()->trial = i;
        fault = damage_trial(&t, &clean, &x, mutant);
    }
    return (fault ? fault : damage_past(&t, &clean, &x));
}
