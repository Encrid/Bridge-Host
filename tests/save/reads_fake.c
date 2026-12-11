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
static const fake_field_t VEC_LONG[] = {
    { "xx", BRIDGE_FIELD_FLOAT, 0, 0, nullptr },
    { "y", BRIDGE_FIELD_FLOAT, 4, 0, nullptr }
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

static const fake_type_t *find(fake_t *f, const char *name, uint32_t index,
    fake_type_t *grown)
{
    const char *hidden = f->fault == FAKE_UNKNOWN_VEC ? "game:Vec" : "";

    hidden = f->fault == FAKE_UNKNOWN_MODE ? "game:Mode" : hidden;
    if (name && !strcmp(name, hidden))
        return (nullptr);
    for (uint32_t i = 0; name && i < FAKE_TYPES; i++)
        if (!strcmp(TYPES[i].name, name))
            index = i;
    if (index >= FAKE_TYPES || (name && strcmp(TYPES[index].name, name)))
        return (nullptr);
    *grown = TYPES[index];
    if (name && index == 6 && f->describes > FAKE_PASS
        && f->fault == FAKE_GROW)
        grown->field_count = 3;
    if (index == 6 && f->describes > FAKE_PASS && f->fault == FAKE_GROW_NAME)
        grown->fields = VEC_LONG;
    return (grown);
}

static uint32_t put_text(uint8_t *out, uint32_t *end, const char *text)
{
    uint32_t at = *end;
    size_t len = strlen(text);

    memcpy(out + at, text, len);
    *end += (uint32_t)len;
    return (at);
}

static void put_rows(const fake_type_t *t, uint8_t *out, uint32_t *end)
{
    const fake_field_t *s = t->fields;
    bridge_field_t f = {};

    for (uint32_t i = 0; i < t->field_count; i++, s++) {
        f = (bridge_field_t){ 0, (uint32_t)strlen(s->name), s->offset,
            s->count, s->kind, 0, s->type ? (uint32_t)strlen(s->type) : 0 };
        f.name = put_text(out, end, s->name);
        f.type = s->type ? put_text(out, end, s->type) : 0;
        memcpy(out + sizeof(bridge_description_t) + i * sizeof(f), &f,
            sizeof(f));
    }
}

uint32_t fake_build(fake_t *f, const char *name, uint32_t index,
    uint8_t *out)
{
    fake_type_t grown = {};
    const fake_type_t *t = find(f, name, index, &grown);
    bridge_description_t d = {};
    uint32_t end = 0;

    if (!t)
        return (0);
    d = (bridge_description_t){ { 0, (uint32_t)strlen(t->name), t->kind,
        t->size, 4, 0, 0, 0, t->storage, BRIDGE_ON_DESTROY_REMOVE },
        sizeof(d), t->field_count, 0, 0 };
    end = (uint32_t)(sizeof(d) + t->field_count * sizeof(bridge_field_t));
    d.declaration.name = put_text(out, &end, t->name);
    put_rows(t, out, &end);
    memcpy(out, &d, sizeof(d));
    fake_spoil(t, f->fault, out, &end);
    return (end);
}
