/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "changes.h"

static const enum bridge_field_kind KINDS[] = { BRIDGE_FIELD_BOOL,
    BRIDGE_FIELD_CHAR, BRIDGE_FIELD_INT8, BRIDGE_FIELD_UINT16,
    BRIDGE_FIELD_INT32, BRIDGE_FIELD_UINT64, BRIDGE_FIELD_STRUCT,
    BRIDGE_FIELD_BITMASK };
static const char *const NAMES[CHANGE_FIELDS] = { "a", "b", "c", "d", "e",
    "f", "g", "h" };
static const fake_field_t INNER[] = {
    { "x", BRIDGE_FIELD_INT16, 0, 0, nullptr },
    { "y", BRIDGE_FIELD_UINT8, 2, 0, nullptr },
    { "z", BRIDGE_FIELD_CHAR, 3, 4, nullptr }
};
static const fake_constant_t CONSTANTS[] = { { "one", 1 }, { "two", 2 },
    { "four", 4 } };

uint32_t change_item_size(const fake_field_t *f)
{
    static const uint8_t SIZES[] = { 0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8 };

    if (f->type)
        return (f->kind == BRIDGE_FIELD_STRUCT ? CHANGE_PAIR
            : change_get()->types[CHANGE_WHOLE].size);
    return (SIZES[f->kind]);
}

static uint32_t draw_fields(uint32_t count, enum bridge_field_kind whole)
{
    fake_field_t *f = change_get()->fields;
    uint32_t at = 0;

    for (uint32_t i = 0; i < count; i++, f++) {
        *f = (fake_field_t){ NAMES[i], KINDS[change_pick(8)], at,
            change_pick(CHANGE_ITEMS + 1), nullptr };
        if (f->kind == BRIDGE_FIELD_STRUCT)
            f->type = "t:Inner";
        if (f->kind == BRIDGE_FIELD_BITMASK) {
            f->type = "t:Whole";
            f->kind = whole;
        }
        at += (change_item_size(f) * (f->count ? f->count : 1) + 7) & ~7U;
    }
    return (at);
}

void change_draw_types(void)
{
    change_t *c = change_get();
    const uint32_t count = 1 + change_pick(CHANGE_FIELDS);
    const bool bits = change_pick(2);

    c->types[CHANGE_INNER] = (fake_type_t){ "t:Inner", BRIDGE_STRUCT,
        CHANGE_PAIR, 2, BRIDGE_TABLE, INNER, 3, nullptr, 0 };
    c->types[CHANGE_WHOLE] = (fake_type_t){ "t:Whole", bits ? BRIDGE_BITMASK
        : BRIDGE_ENUM, 1U << change_pick(4), 1, BRIDGE_TABLE, nullptr, 0,
        CONSTANTS, 3 };
    c->types[CHANGE_ROOT] = (fake_type_t){ "t:Root", BRIDGE_STRUCT, 0, 8,
        BRIDGE_TABLE, c->fields, count, nullptr, 0 };
    c->types[CHANGE_ROOT].size = draw_fields(count, bits
        ? BRIDGE_FIELD_BITMASK : BRIDGE_FIELD_ENUM);
}
