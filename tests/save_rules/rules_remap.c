/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_save.h"

static const uint64_t SAVED[] = { 5, 9, 12 };
static const uint32_t REFS[] = { 16, 24 };
static const char *const NAMES[] = { "'game:Body.target'",
    "'game:Body.aim.at'" };
constexpr uint32_t SAVED_COUNT = sizeof(SAVED) / sizeof(SAVED[0]);
constexpr uint64_t NEW_FIRST = 100;
constexpr uint32_t BODY_PLAIN = 16;

static uint64_t draw_ref(uint64_t *x, uint32_t kind, bool keep)
{
    uint64_t far = rule_next(x) | 1ULL << 40;

    rule_reach()->counts[kind]++;
    rule_reach()->counts[3] += kind == 0 && keep;
    if (kind == 0)
        return (SAVED[rule_next(x) % SAVED_COUNT]);
    return (kind == 1 ? far : 0);
}

static uint64_t expect_ref(uint64_t was, bool keep, bool mutant)
{
    for (uint32_t k = 0; k < SAVED_COUNT; k++)
        if (was == SAVED[k])
            return (keep || mutant ? was : NEW_FIRST + k);
    return (0);
}

static uint32_t remap_world(world_t *w, uint64_t *x, int trial, bool keep)
{
    uint32_t kind;
    uint32_t far = 0;

    *w = (world_t){};
    (void)world_shape(w, "refs");
    world_fill(w);
    for (uint32_t k = 0; k < 4; k++) {
        if (k % 2 == 0)
            rule_spoil(x, w->rows[0][k / 2].cell, BODY_PLAIN);
        kind = (uint32_t)(rule_next(x) % 3);
        kind = !rule_reach()->index && trial < 3 ? (uint32_t)trial : kind;
        far = (far + (kind == 1)) | (kind == 1 ? 256U << k % 2 : 0);
        memcpy(w->rows[0][k / 2].cell + REFS[k % 2],
            &(uint64_t){ draw_ref(x, kind, keep) }, 8);
    }
    return (far);
}

static const char *remap_fault(const test_t *t, const save_result_t *r,
    uint32_t far, bool mutant)
{
    const world_row_t *was;
    uint64_t got;
    uint64_t saved;

    for (uint32_t f = 0; f < 2; f++)
        if (!strstr(r->cut, NAMES[f]) != !(far & 256U << f))
            return ("the cut names a field with no reference outside, or "
                "leaves out one with such a reference");
    for (uint32_t k = 0; k < 2 * t->into.counts[0]; k++) {
        was = memcmp(t->from.rows[0][0].cell, t->into.rows[0][k / 2].cell,
            BODY_PLAIN) ? &t->from.rows[0][1] : &t->from.rows[0][0];
        memcpy(&got, t->into.rows[0][k / 2].cell + REFS[k % 2], 8);
        memcpy(&saved, was->cell + REFS[k % 2], 8);
        if (got != expect_ref(saved, t->c.ids == SAVE_KEEP_IDS, mutant))
            return ("a reference does not name the loaded entity of its saved "
                "id, or a reference outside the save is not 0");
    }
    return (t->into.counts[0] == 2 ? nullptr : "the load lost a row");
}

const char *seed_remap(uint64_t x, bool mutant)
{
    static test_t t;
    static save_result_t r;
    const char *fault = nullptr;
    uint32_t far;

    for (int i = 0; !fault && i < RULE_TRIALS; i++) {
        far = remap_world(&t.from, &x, i, i % 4 == 3);
        t.len = rule_write(&t.from, t.bytes, &fault);
        t.into = (world_t){};
        (void)world_shape(&t.into, "refs");
        t.c = (save_load_config_t){ .bytes = t.bytes, .len = t.len,
            .ids = i % 4 == 3 ? SAVE_KEEP_IDS : SAVE_NEW_IDS };
        if (!fault && rule_load(&t.into, &t.c, &r))
            fault = r.why[0] ? r.why : "the load refuses";
        if (!fault && r.cuts != (far & 255))
            fault = "the count of cut references is not the count outside";
        fault = fault ? fault : remap_fault(&t, &r, far, mutant);
    }
    return (fault);
}
