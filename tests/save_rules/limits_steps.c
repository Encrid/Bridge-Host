/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"
#include "rules_save.h"

static uint64_t count_steps(uint32_t types, uint32_t wide, uint32_t leaf)
{
    uint64_t visits = 1;
    uint64_t steps = 0;

    for (uint32_t t = 0; t + 1 < types; t++) {
        steps += visits * wide * (1 + (uint64_t)types);
        visits *= wide;
    }
    return (steps + visits * leaf);
}

static void describe_paths(uint32_t types, uint32_t wide, uint32_t leaf)
{
    limit_clear(types);
    limit_get()->many = true;
    limit_get()->types[types - 1].size = 8;
    for (uint32_t f = 0; f < leaf; f++)
        limit_add(types - 1, BRIDGE_FIELD_UINT8, 0, 0);
    for (uint32_t t = 0; t + 1 < types; t++) {
        limit_get()->types[t].size = 8;
        for (uint32_t f = 0; f < wide; f++)
            limit_add(t, BRIDGE_FIELD_STRUCT, 0, 0);
    }
    limit_describe(types);
}

const char *seed_paths(uint64_t x, bool mutant)
{
    const uint32_t types = 5 + (uint32_t)(rule_next(&x) % 4);
    const uint32_t leaf = 1 + (uint32_t)(rule_next(&x) % LIMIT_FIELDS);
    uint32_t wide = 2;
    bool many = false;

    while (wide < LIMIT_FIELDS && count_steps(types, wide, leaf)
        <= LIMIT_STEPS)
        wide++;
    wide -= rule_reach()->index % 2;
    many = count_steps(types, wide, leaf) > LIMIT_STEPS;
    describe_paths(types, wide, leaf);
    rule_reach()->counts[many]++;
    if (limit_is_taken() != (!many != mutant))
        return ("a type is not refused for its many steps");
    return (nullptr);
}
