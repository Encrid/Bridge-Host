/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "rules_save.h"

static uint32_t put_type(uint32_t type, uint32_t inner, uint64_t *x)
{
    static const enum bridge_field_kind KINDS[] = { BRIDGE_FIELD_TEXT,
        BRIDGE_FIELD_REF_KEEP };
    uint32_t size = 0;
    uint32_t count = (uint32_t)(rule_next(x) % 4);

    if (inner && rule_next(x) & 1) {
        limit_add(type, BRIDGE_FIELD_TEXT, size, 0);
        size += 8;
    }
    if (inner) {
        limit_add(type, BRIDGE_FIELD_STRUCT, size, count);
        size += inner * (count ? count : 1);
    }
    limit_add(type, KINDS[rule_next(x) & 1], size, inner ? 0 : count);
    size += 8 * (inner || !count ? 1 : count);
    limit_get()->types[type].size = size;
    return (size);
}

static void expect(uint32_t type, uint32_t base, uint32_t *out,
    uint32_t *count)
{
    const fake_type_t *t = &limit_get()->types[type];
    const fake_field_t *f = t->fields;
    uint32_t at;

    for (uint32_t i = 0; i < t->field_count; i++, f++)
        for (uint32_t k = 0; k < (f->count ? f->count : 1); k++) {
            at = base + f->offset + k * (f->type ? t[1].size : 8);
            if (f->type)
                expect(type + 1, at, out, count);
            else if (f->kind == BRIDGE_FIELD_TEXT)
                out[(*count)++] = at;
        }
}

static const char *inside_trial(uint64_t *x, uint32_t types, bool mutant)
{
    static uint32_t want[LIMIT_SEEN];
    limit_t *l = limit_get();
    uint32_t count = 0;
    uint32_t bad = (uint32_t)(rule_next(x) % types);

    rule_reach()->counts[bad ? 1 : 0]++;
    expect(0, 0, want, &count);
    if (bad) {
        l->types[bad].size = (uint32_t)(rule_next(x) % l->types[bad].size);
        rule_reach()->counts[2] += !l->types[bad].size;
    }
    limit_describe(types);
    if (limit_is_taken() != (!bad != mutant))
        return (bad ? "a struct with a field past its own end is taken"
            : "a right description is refused");
    if (!bad && (l->seen_count != count
        || memcmp(l->seen, want, count * sizeof(*want))))
        return ("the walk gives other lists than the fields");
    return (nullptr);
}

const char *seed_inside(uint64_t x, bool mutant)
{
    const char *fault = nullptr;
    uint32_t types;
    uint32_t size;

    for (int i = 0; !fault && i < 4 * RULE_TRIALS; i++) {
        types = 1 + (uint32_t)(rule_next(&x) % 5);
        limit_clear(types);
        size = 0;
        for (uint32_t t = types; t > 0; t--)
            size = put_type(t - 1, size, &x);
        fault = inside_trial(&x, types, mutant);
    }
    return (fault);
}
