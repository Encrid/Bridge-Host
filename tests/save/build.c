/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "fake.h"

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

uint32_t fake_describe(const fake_type_t *t, uint8_t *out)
{
    bridge_description_t d = (bridge_description_t){ {
        sizeof(bridge_declaration_t), 0, (uint32_t)strlen(t->name), t->kind,
        t->size, 4, 0, 0, 0, t->storage, BRIDGE_ON_DESTROY_REMOVE },
        sizeof(d), t->field_count, 0, 0, BRIDGE_ON_CLONE_COPY };
    uint32_t end = (uint32_t)(sizeof(d) + t->field_count
        * sizeof(bridge_field_t));

    d.declaration.name = put_text(out, &end, t->name);
    put_rows(t, out, &end);
    memcpy(out, &d, sizeof(d));
    return (end);
}

const char *show_name(const save_type_t *t)
{
    static char name[SAVE_NAME_MOST + 1];
    const bridge_description_t *d = t->described[0].at;

    snprintf(name, sizeof(name), "%.*s", (int)d->declaration.name_len,
        (const char *)d + d->declaration.name);
    return (name);
}

const bridge_description_t *show_find(const save_type_t *t,
    const bridge_description_t *d, const bridge_field_t *f)
{
    const bridge_description_t *sub = nullptr;

    for (uint32_t i = 0; f->type_len && i < t->described_count; i++) {
        sub = t->described[i].at;
        if (sub->declaration.name_len == f->type_len && !memcmp((const char *)
            sub + sub->declaration.name, (const char *)d + f->type,
            f->type_len))
            return (sub);
    }
    return (nullptr);
}
