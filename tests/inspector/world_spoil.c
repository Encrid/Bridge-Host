/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stddef.h>
#include <string.h>

#include "world_fake.h"

constexpr uint32_t FIELDS = sizeof(bridge_description_t);
constexpr uint32_t ROW = sizeof(bridge_field_t);
constexpr uint32_t MODE = FIELDS + 12 * ROW;
constexpr uint32_t CONSTANTS = (FIELDS + 7) & ~7U;
constexpr uint32_t NAME = offsetof(bridge_description_t,
    declaration.name);
constexpr uint32_t NAME_LEN = offsetof(bridge_description_t,
    declaration.name_len);
constexpr uint32_t KIND = offsetof(bridge_description_t,
    declaration.kind);
constexpr uint32_t SIZE = offsetof(bridge_description_t,
    declaration.size);
constexpr uint32_t STORAGE = offsetof(bridge_description_t,
    declaration.storage);

static const fake_spoil_t SPOILS[] = {
    { FAKE_FIELDS_ALIGN, offsetof(bridge_description_t, fields), nullptr,
        FIELDS + 2, 0 },
    { FAKE_CONSTANTS_ALIGN, offsetof(bridge_description_t, constants),
        nullptr, 4, 0 },
    { FAKE_FIELDS_OUT, offsetof(bridge_description_t, field_count), nullptr,
        FAKE_BIG, 0 },
    { FAKE_CONSTANTS_OUT, offsetof(bridge_description_t, constant_count),
        nullptr, FAKE_BIG, 0 },
    { FAKE_NAME_AT, NAME, nullptr, FAKE_BIG, 0 },
    { FAKE_NAME_LEN, NAME_LEN, nullptr, FAKE_BIG, 0 },
    { FAKE_FIELD_KIND, FIELDS + 16, "game:Body", 21, 0 },
    { FAKE_LIST_TYPE, FIELDS + 24, "game:Zone", 3, 0 },
    { FAKE_LIST_ROOM, FIELDS + 12, "game:Zone", 0, 0 },
    { FAKE_LIST_PAST, FIELDS + ROW + 12, "game:Zone", 3, 0 },
    { FAKE_FIELD_NAME, FIELDS, "game:Body", FAKE_BIG, 0 },
    { FAKE_FIELD_PAST, FIELDS + 8, "game:Body", 200, 0 },
    { FAKE_FIELD_TYPE_OUT, MODE + 20, "game:Body", FAKE_BIG, 0 },
    { FAKE_TYPE_EMPTY, MODE + 24, "game:Body", 0, 0 },
    { FAKE_TYPE_LONG, MODE + 20, "game:Body", 0, 0 },
    { FAKE_TYPE_LONG, MODE + 24, "game:Body", 130, 0 },
    { FAKE_ENUM_SIZE, SIZE, "game:Mode", 0, 0 },
    { FAKE_CONSTANT_NAME, CONSTANTS + 8, "game:Mode", FAKE_BIG, 0 },
    { FAKE_BITMASK_NAME, CONSTANTS + 8, "game:Flags", FAKE_BIG, 0 },
    { FAKE_DECLARED_KIND, KIND, "game:Vec", 9, 0 },
    { FAKE_STORAGE, STORAGE, "game:Vec", 9, 0 },
    { FAKE_HIT_TEXT, FIELDS + 7 * ROW + 16, "game:Hit", 15, 0 },
    { FAKE_HIT_KIND, FIELDS + 7 * ROW + 16, "game:Hit", 21, 0 },
    { FAKE_HIT_PAST, FIELDS + 7 * ROW + 8, "game:Hit", 56, 0 },
    { FAKE_HIT_NAME, FIELDS + 7 * ROW, "game:Hit", FAKE_BIG, 0 },
    { FAKE_HIT_HUGE, SIZE, "game:Hit", FAKE_BIG, 0 },
    { FAKE_LIST_TEXT, FIELDS + 20, "game:Zone", FAKE_BIG, 0 },
    { FAKE_LIST_UNNAMED, FIELDS + 24, "game:Zone", 0, 0 },
    { FAKE_LOOP_UNNAMED, FIELDS + 24, "game:Loop", 0, 0 },
    { FAKE_LIST_LONG, FIELDS + 24, "game:Zone", 130, 0 },
    { FAKE_VEC_KIND, FIELDS + 15 * ROW + 16, "game:Body", 11, 0 },
    { FAKE_VEC_KIND, FIELDS + 16, "game:Vec", 21, 0 }
};
constexpr size_t SPOIL_COUNT = sizeof(SPOILS) / sizeof(SPOILS[0]);

void fake_spoil(const fake_type_t *t, int fault, uint8_t *out, uint32_t *end)
{
    const fake_spoil_t *s = SPOILS;

    for (size_t i = 0; i < SPOIL_COUNT; i++, s++)
        if (s->fault == fault && (!s->type || !strcmp(s->type, t->name)))
            memcpy(out + s->at, &s->value, sizeof(s->value));
    if (fault == FAKE_SHORT)
        *end = 8;
}
