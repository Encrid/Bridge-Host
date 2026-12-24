/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"
#include "rules_save.h"

static uint32_t draw_heads(uint64_t *x, uint32_t most)
{
    uint32_t heads = 0;
    uint32_t count;

    limit_clear(1);
    limit_get()->types[0].size = 8 * most;
    for (uint32_t f = rule_next(x) % 6 + 1; f > 0; f--) {
        count = 1 + (uint32_t)(rule_next(x) % most);
        limit_add(0, BRIDGE_FIELD_TEXT, 8 * (most - count), count);
        heads += count;
    }
    limit_describe(1);
    return (heads);
}

const char *seed_heads(uint64_t x, bool mutant)
{
    uint32_t most;
    uint32_t heads;

    for (int i = 0; i < RULE_TRIALS; i++) {
        most = 1 + (uint32_t)(rule_next(&x) % 64);
        heads = draw_heads(&x, most);
        rule_reach()->counts[heads > most]++;
        if (limit_is_taken() != ((heads <= most) != mutant))
            return ("a type is not refused for more texts than it has room");
    }
    return (nullptr);
}

const char *seed_arrays(uint64_t x, bool mutant)
{
    limit_t *l = limit_get();
    uint32_t outer = 1 + (uint32_t)(rule_next(&x) % 64);
    uint32_t inner = LIMIT_LONG / outer;

    inner += (uint32_t)(rule_next(&x) % inner);
    limit_clear(3);
    l->types[2].size = 1;
    limit_add(2, BRIDGE_FIELD_UINT8, 0, 0);
    l->types[1].size = inner;
    limit_add(1, BRIDGE_FIELD_STRUCT, 0, inner);
    l->types[0].size = outer * inner + 8;
    limit_add(0, BRIDGE_FIELD_STRUCT, 0, outer);
    limit_add(0, BRIDGE_FIELD_TEXT, outer * inner, 0);
    limit_describe(3);
    if (limit_is_taken() == mutant)
        return ("an array of many structs with no list is refused");
    return (l->seen_count == 1 && l->seen[0] == outer * inner ? nullptr
        : "the text after an array has another place");
}
