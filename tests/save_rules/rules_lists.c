/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_save.h"

static const list_t LISTS[] = { { 2, 0, 1, 3 }, { 5, 0, 2, 3 },
    { 5, 12, 12, 1 }, { 5, 32, 1, 3 } };
constexpr uint32_t LIST_COUNT = sizeof(LISTS) / sizeof(LISTS[0]);

uint64_t rule_get_id(uint64_t id, bool keep)
{
    if (keep || !id)
        return (id);
    return (100 + (id > 5) + (id > 9));
}

const world_row_t *rule_find_row(const world_t *w, uint32_t type,
    uint64_t id)
{
    for (uint32_t r = 0; r < w->counts[type]; r++)
        if (w->rows[type][r].id == id)
            return (&w->rows[type][r]);
    return (nullptr);
}

void rule_spoil_counts(world_t *w, uint64_t *x)
{
    const list_t *f = LISTS;
    world_row_t *row;
    uint32_t count;

    for (uint32_t k = 0; k < LIST_COUNT; k++, f++) {
        row = &w->rows[f->type][f->type == 2];
        count = (uint32_t)(rule_next(x) % (f->most + 1));
        count = rule_reach()->index ? count : f->most;
        memcpy(row->cell + f->at + 4, &count, sizeof(count));
    }
}

static bool same_items(const void *const *arenas, const uint8_t *was,
    const uint8_t *now, uint32_t width)
{
    bridge_items_t a = {};
    bridge_items_t b = {};

    memcpy(&a, was, sizeof(a));
    memcpy(&b, now, sizeof(b));
    return (a.count == b.count && !memcmp((const char *)arenas[0] + a.at,
        (const char *)arenas[1] + b.at, (size_t)a.count * width));
}

const char *rule_same_lists(const world_t *from, const world_t *into,
    bool keep)
{
    const void *arenas[] = { from->arena, into->arena };
    const world_row_t *want;
    const world_row_t *got;
    const list_t *f;

    if (into->counts[5] != from->counts[5])
        return ("a type with lists has another count of rows");
    for (uint32_t k = 0; k < LIST_COUNT * WORLD_ROWS; k++) {
        f = &LISTS[k / WORLD_ROWS];
        want = &from->rows[f->type][k % WORLD_ROWS];
        if (k % WORLD_ROWS >= from->counts[f->type])
            continue;
        got = rule_find_row(into, f->type, rule_get_id(want->id, keep));
        if (!got || !same_items(arenas, want->cell + f->at,
            got->cell + f->at, f->width))
            return ("the items of a list or of a text do not round-trip");
    }
    return (nullptr);
}
