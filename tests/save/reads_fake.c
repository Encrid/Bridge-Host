/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "reads.h"

static const fake_field_t BODY[] = {
    { "hp", BRIDGE_FIELD_INT32, 0, 0, nullptr },
    { "pos", BRIDGE_FIELD_STRUCT, 4, 0, "game:Vec" },
    { "mode", BRIDGE_FIELD_ENUM, 12, 0, "game:Mode" },
    { "flags", BRIDGE_FIELD_BITMASK, 14, 0, "game:Flags" },
    { "name", BRIDGE_FIELD_TEXT, 16, 0, nullptr },
    { "tags", BRIDGE_FIELD_TEXT, 24, 2, nullptr },
    { "pts", BRIDGE_FIELD_STRUCT, 40, 2, "game:Vec" },
    { "alive", BRIDGE_FIELD_BOOL, 56, 0, nullptr }
};
static const fake_field_t VEC[] = {
    { "x", BRIDGE_FIELD_FLOAT, 0, 0, nullptr },
    { "y", BRIDGE_FIELD_FLOAT, 4, 0, nullptr },
    { "z", BRIDGE_FIELD_FLOAT, 8, 0, nullptr }
};
static const fake_field_t LEVEL[] = { { "level", BRIDGE_FIELD_UINT8, 0, 0,
    nullptr } };
static const fake_field_t VALUE[] = { { "value", BRIDGE_FIELD_INT32, 0, 0,
    nullptr } };
static const fake_field_t LOOP[] = { { "next", BRIDGE_FIELD_STRUCT, 0, 0,
    "game:Loop" } };
static const fake_type_t TYPES[] = {
    { "game:Body", BRIDGE_STRUCT, 64, BRIDGE_TABLE, BODY, 8, 0 },
    { "game:Dead", BRIDGE_TAG, 0, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Flags", BRIDGE_BITMASK, 2, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Lit", BRIDGE_STRUCT, 1, BRIDGE_TOGGLE, LEVEL, 1, 0 },
    { "game:Mode", BRIDGE_ENUM, 1, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Score", BRIDGE_STRUCT, 4, BRIDGE_SPARSE_SET, VALUE, 1, 0 },
    { "game:Vec", BRIDGE_STRUCT, 8, BRIDGE_TABLE, VEC, 2, 0 },
    { "game:World", BRIDGE_STRUCT, 4, BRIDGE_SINGLETON, VALUE, 1, 0 },
    { "game:Loop", BRIDGE_STRUCT, 8, BRIDGE_TABLE, LOOP, 1, 0 }
};

static const fake_type_t *find(const fake_t *f, uint32_t index)
{
    const char *hidden = f->fault == FAKE_UNKNOWN_VEC ? "game:Vec" : "";

    hidden = f->fault == FAKE_UNKNOWN_MODE ? "game:Mode" : hidden;
    if (index >= FAKE_TYPES)
        return (nullptr);
    if (!strcmp(TYPES[index].name, hidden))
        return (&TYPES[FAKE_TYPES - 1]);
    return (&TYPES[index]);
}

uint32_t fake_build(const fake_t *f, uint32_t index, uint8_t *out)
{
    const fake_type_t *t = find(f, index);
    uint32_t end = 0;

    if (!t)
        return (0);
    end = fake_describe(t, out);
    fake_spoil(t, f->fault, out, &end);
    return (end);
}
