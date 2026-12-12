/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world_fake.h"

static const fake_field_t BODY[] = {
    { "alive", BRIDGE_FIELD_BOOL, 0, 0, nullptr },
    { "c", BRIDGE_FIELD_CHAR, 1, 0, nullptr },
    { "i8", BRIDGE_FIELD_INT8, 2, 0, nullptr },
    { "u8", BRIDGE_FIELD_UINT8, 3, 0, nullptr },
    { "i16", BRIDGE_FIELD_INT16, 4, 0, nullptr },
    { "u16", BRIDGE_FIELD_UINT16, 6, 0, nullptr },
    { "i32", BRIDGE_FIELD_INT32, 8, 0, nullptr },
    { "u32", BRIDGE_FIELD_UINT32, 12, 0, nullptr },
    { "i64", BRIDGE_FIELD_INT64, 16, 0, nullptr },
    { "u64", BRIDGE_FIELD_UINT64, 24, 0, nullptr },
    { "f", BRIDGE_FIELD_FLOAT, 32, 0, nullptr },
    { "d", BRIDGE_FIELD_DOUBLE, 40, 0, nullptr },
    { "mode", BRIDGE_FIELD_ENUM, 48, 0, "game:Mode" },
    { "flags", BRIDGE_FIELD_BITMASK, 52, 0, "game:Flags" },
    { "name", BRIDGE_FIELD_TEXT, 56, 2, nullptr },
    { "pos", BRIDGE_FIELD_STRUCT, 72, 0, "game:Vec" },
    { "label", BRIDGE_FIELD_CHAR, 80, 6, nullptr },
    { "pair", BRIDGE_FIELD_INT16, 86, 2, nullptr },
    { "keep", BRIDGE_FIELD_REF_KEEP, 96, 0, nullptr },
    { "clear", BRIDGE_FIELD_REF_CLEAR, 104, 0, nullptr },
    { "cascade", BRIDGE_FIELD_REF_CASCADE, 112, 0, nullptr }
};
static const fake_field_t VEC[] = {
    { "x", BRIDGE_FIELD_FLOAT, 0, 0, nullptr },
    { "y", BRIDGE_FIELD_FLOAT, 4, 0, nullptr }
};
static const fake_field_t ZONE[] = {
    { "steps", BRIDGE_FIELD_LIST, 0, 2, "uint16_t" },
    { "spots", BRIDGE_FIELD_LIST, 12, 1, "game:Vec" },
    { "tag", BRIDGE_FIELD_TEXT, 28, 0, nullptr }
};
static const fake_field_t HIT[] = {
    { "target", BRIDGE_FIELD_REF_KEEP, 0, 0, nullptr },
    { "power", BRIDGE_FIELD_FLOAT, 8, 0, nullptr },
    { "mode", BRIDGE_FIELD_ENUM, 12, 0, "game:Mode" },
    { "flags", BRIDGE_FIELD_BITMASK, 16, 0, "game:Flags" },
    { "at", BRIDGE_FIELD_STRUCT, 20, 0, "game:Vec" },
    { "code", BRIDGE_FIELD_CHAR, 28, 4, nullptr },
    { "steps", BRIDGE_FIELD_INT16, 32, 2, nullptr },
    { "ok", BRIDGE_FIELD_BOOL, 36, 0, nullptr },
    { "tier", BRIDGE_FIELD_UINT8, 37, 0, nullptr },
    { "ratio", BRIDGE_FIELD_DOUBLE, 40, 0, nullptr },
    { "big", BRIDGE_FIELD_UINT64, 48, 0, nullptr }
};
static const fake_field_t ONE_BYTE[] = { { "level", BRIDGE_FIELD_UINT8, 0, 0,
    nullptr } };
static const fake_field_t ONE_INT[] = { { "value", BRIDGE_FIELD_INT32, 0, 0,
    nullptr } };
static const fake_field_t LOOP[] = { { "next", BRIDGE_FIELD_STRUCT, 0, 0,
    "game:Loop" } };
static const fake_constant_t FLAGS[] = { { "fast", 1 }, { "hidden", 4 },
    { "none", 0 } };
static const fake_constant_t MODES[] = { { "idle", 0 }, { "walk", 1 },
    { "run", 2 }, { "max", 4294967295 } };
static const fake_type_t TYPES[FAKE_TYPES] = {
    { "game:Body", BRIDGE_STRUCT, 120, 8, BRIDGE_TABLE, BODY, 21, nullptr,
        0 },
    { "game:Dead", BRIDGE_TAG, 0, 1, BRIDGE_TABLE, nullptr, 0, nullptr, 0 },
    { "game:Flags", BRIDGE_BITMASK, 4, 4, BRIDGE_TABLE, nullptr, 0, FLAGS, 3 },
    { "game:Lit", BRIDGE_STRUCT, 1, 1, BRIDGE_TOGGLE, ONE_BYTE, 1, nullptr, 0 },
    { "game:Loop", BRIDGE_STRUCT, 8, 8, BRIDGE_TABLE, LOOP, 1, nullptr, 0 },
    { "game:Mode", BRIDGE_ENUM, 4, 4, BRIDGE_TABLE, nullptr, 0, MODES, 4 },
    { "game:Score", BRIDGE_STRUCT, 4, 4, BRIDGE_SPARSE_SET, ONE_INT, 1,
        nullptr, 0 },
    { "game:Vec", BRIDGE_STRUCT, 8, 4, BRIDGE_TABLE, VEC, 2, nullptr, 0 },
    { "game:World", BRIDGE_STRUCT, 4, 4, BRIDGE_SINGLETON, ONE_INT, 1,
        nullptr, 0 },
    { "game:Zone", BRIDGE_STRUCT, 36, 4, BRIDGE_TABLE, ZONE, 3, nullptr, 0 },
    { "game:Hit", BRIDGE_STRUCT, 56, 8, BRIDGE_MESSAGE, HIT, 11, nullptr, 0 },
    { "game:Ring", BRIDGE_STRUCT, 8, 8, BRIDGE_MESSAGE, LOOP, 1, nullptr, 0 }
};

const fake_type_t *fake_find(const char *name, uint32_t index, int fault)
{
    if (name && fault == FAKE_UNKNOWN_TYPE && !strcmp(name, "game:Vec"))
        return (nullptr);
    for (uint32_t i = 0; name && i < FAKE_TYPES; i++)
        if (!strcmp(TYPES[i].name, name))
            return (&TYPES[i]);
    return (!name && index < FAKE_TYPES ? &TYPES[index] : nullptr);
}

static uint32_t put_text(uint8_t *out, uint32_t *end, const char *text)
{
    uint32_t at = *end;
    size_t len = strlen(text);

    memcpy(out + at, text, len);
    *end += (uint32_t)len;
    return (at);
}

static void put_rows(const fake_type_t *t, uint8_t *out, uint32_t *end,
    const bridge_description_t *d)
{
    bridge_field_t f = {};
    bridge_constant_t c = {};

    for (uint32_t i = 0; i < t->field_count; i++) {
        f = (bridge_field_t){ 0, (uint32_t)strlen(t->fields[i].name),
            t->fields[i].offset, t->fields[i].count, t->fields[i].kind, 0, 0 };
        f.name = put_text(out, end, t->fields[i].name);
        f.type_len = t->fields[i].type
            ? (uint32_t)strlen(t->fields[i].type) : 0;
        f.type = t->fields[i].type ? put_text(out, end, t->fields[i].type) : 0;
        memcpy(out + d->fields + i * sizeof(f), &f, sizeof(f));
    }
    for (uint32_t i = 0; i < t->constant_count; i++) {
        c = (bridge_constant_t){ t->constants[i].value, 0,
            (uint32_t)strlen(t->constants[i].name) };
        c.name = put_text(out, end, t->constants[i].name);
        memcpy(out + d->constants + i * sizeof(c), &c, sizeof(c));
    }
}

uint32_t fake_build(const fake_type_t *t, int fault, uint8_t *out)
{
    bridge_description_t d = { { sizeof(bridge_declaration_t), 0,
        (uint32_t)strlen(t->name), t->kind, t->size, t->align, 0, 0, 0,
        t->storage, BRIDGE_ON_DESTROY_REMOVE },
        sizeof(d), t->field_count, 0, t->constant_count, BRIDGE_ON_CLONE_COPY };
    uint32_t end = 0;

    d.constants = (uint32_t)(sizeof(d) + t->field_count
        * sizeof(bridge_field_t) + 7) & ~7U;
    end = d.constants + t->constant_count * (uint32_t)sizeof(bridge_constant_t);
    d.declaration.name = put_text(out, &end, t->name);
    put_rows(t, out, &end, &d);
    memcpy(out, &d, sizeof(d));
    fake_spoil(t, fault, out, &end);
    return (end);
}
