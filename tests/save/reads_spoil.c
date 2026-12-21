/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stddef.h>
#include <string.h>

#include "reads.h"

constexpr uint32_t FIELDS = sizeof(bridge_description_t);
constexpr uint32_t ROW = sizeof(bridge_field_t);
constexpr uint32_t NAME = offsetof(bridge_description_t,
    declaration.name);
constexpr uint32_t NAME_LEN = offsetof(bridge_description_t,
    declaration.name_len);

static const fake_spoil_t SPOILS[] = {
    { FAKE_FIELDS_ALIGN, offsetof(bridge_description_t, fields), nullptr,
        FIELDS + 2, 0 },
    { FAKE_FIELDS_OUT, offsetof(bridge_description_t, field_count), nullptr,
        FAKE_BIG, 0 },
    { FAKE_NAME_OUT, NAME, nullptr, FAKE_BIG, 0 },
    { FAKE_FIELD_NAME, FIELDS, "game:Body", FAKE_BIG, 0 },
    { FAKE_FIELD_TYPE, FIELDS + ROW + 20, "game:Body", FAKE_BIG, 0 },
    { FAKE_FIELD_KIND, FIELDS + 16, "game:Body", 20, 0 },
    { FAKE_NAME_EMPTY, NAME_LEN, "game:Body", 0, 0 },
    { FAKE_NAME_LONG, NAME, "game:Body", 0, 0 },
    { FAKE_NAME_LONG, NAME_LEN, "game:Body", 300, 0 },
    { FAKE_STRUCT_EMPTY, FIELDS + ROW + 24, "game:Body", 0, 0 },
    { FAKE_PTS_PAST, FIELDS + 6 * ROW + 8, "game:Body", 60, 0 },
    { FAKE_MODE_EMPTY, FIELDS + 2 * ROW + 24, "game:Body", 0, 0 },
    { FAKE_TAGS_PAST, FIELDS + 5 * ROW + 8, "game:Body", 50, 0 },
    { FAKE_FLAGS_PLAIN, FIELDS + 3 * ROW + 16, "game:Body", BRIDGE_FIELD_UINT16,
        0 },
    { FAKE_FLAGS_PLAIN, FIELDS + 3 * ROW + 24, "game:Body", 0, 0 }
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
