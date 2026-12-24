/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_save.h"

static const char *same_type(const world_t *from, const world_t *into,
    uint32_t type, bool keep)
{
    const uint32_t skip = type == 2 ? sizeof(bridge_text_t) : 0;
    const world_row_t *want = from->rows[type];
    const world_row_t *got;

    if (into->counts[type] != from->counts[type])
        return ("a type has another count of rows");
    for (uint32_t r = 0; r < from->counts[type]; r++, want++) {
        got = rule_find_row(into, type, rule_get_id(want->id, keep));
        if (!got || memcmp(got->cell + skip, want->cell + skip,
            rule_cell_size(from, type) - skip))
            return ("a value does not round-trip");
        if (type == 0 && got->on != want->on)
            return ("a toggle bit does not round-trip");
    }
    return (nullptr);
}

const char *rule_same(const world_t *from, const world_t *into, bool keep)
{
    const char *fault = nullptr;

    for (uint32_t type = 0; !fault && type < 5; type++)
        fault = same_type(from, into, type, keep);
    return (fault ? fault : rule_same_lists(from, into, keep));
}

int rule_reach_check(const rule_t *rule)
{
    const reach_t *reach = rule_reach();
    int missed = 0;

    for (int i = 0; i < RULE_REACH && rule->items[i]; i++) {
        printf("reach %s: %s %u\n", rule->name, rule->items[i],
            reach->counts[i]);
        if (!reach->counts[i])
            missed += printf("seed all: %s never reached %s\n", rule->name,
                rule->items[i]) > 0;
    }
    *rule_reach() = (reach_t){ .steps = rule_reach()->steps };
    return (missed);
}
