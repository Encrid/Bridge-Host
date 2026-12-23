/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_save.h"

static const world_row_t *find_row(const world_t *w, uint32_t type,
    const world_row_t *want, bool keep)
{
    const world_row_t *row = w->rows[type];
    const world_row_t *end = row + w->counts[type];

    while (row < end && ((keep && row->id != want->id)
        || memcmp(row->cell, want->cell, rule_cell_size(w, type))))
        row++;
    return (row < end ? row : nullptr);
}

static const char *same_type(const world_t *from, const world_t *into,
    uint32_t type, bool keep)
{
    const world_row_t *got;

    if (into->counts[type] != from->counts[type])
        return ("a type has another count of rows");
    for (uint32_t r = 0; r < from->counts[type]; r++) {
        got = find_row(into, type, &from->rows[type][r], keep);
        if (!got)
            return ("a value does not round-trip");
        if (type == 0 && got->on != from->rows[0][r].on)
            return ("a toggle bit does not round-trip");
    }
    return (nullptr);
}

static bool has_name(const world_t *into, const world_row_t *want)
{
    bool found = false;

    for (uint32_t i = 0; i < into->counts[2]; i++)
        found |= !memcmp(into->rows[2][i].cell + 8, want->cell + 8, 8);
    return (found);
}

const char *rule_same(const world_t *from, const world_t *into, bool keep)
{
    static const uint32_t PLAIN[] = { 0, 3, 4 };
    const char *fault = nullptr;

    for (uint32_t k = 0; !fault && k < 3; k++)
        fault = same_type(from, into, PLAIN[k], keep);
    for (uint32_t r = 0; !fault && r < from->counts[2]; r++)
        if (!has_name(into, &from->rows[2][r]))
            fault = "an enum, a bitmask or a byte does not round-trip";
    return (fault);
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
    *rule_reach() = (reach_t){};
    return (missed);
}
