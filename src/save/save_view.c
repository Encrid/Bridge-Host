/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

static bool in_room(uint64_t at, uint64_t len, uint64_t size)
{
    return (at <= size && len <= size - at);
}

static bool check_fields(const bridge_description_t *d, uint64_t size)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    bool good = true;

    for (uint32_t i = 0; good && i < d->field_count; i++, f++)
        good = in_room(f->name, f->name_len, size)
            && in_room(f->type, f->type_len, size)
            && (uint32_t)f->kind - 1 < BRIDGE_FIELD_LIST;
    return (good);
}

const bridge_description_t *save_view(const bridge_buffer_t *b)
{
    const bridge_description_t *d = b->at;
    uint32_t name_len = 0;

    if (!d || b->len < sizeof(*d) || (uintptr_t)d % 8)
        return (nullptr);
    name_len = d->declaration.name_len;
    if (d->fields % 4 || name_len - 1 >= SAVE_NAME_MOST)
        return (nullptr);
    if (!in_room(d->fields, (uint64_t)d->field_count * sizeof(bridge_field_t),
        b->len) || !in_room(d->declaration.name, name_len, b->len))
        return (nullptr);
    return (check_fields(d, b->len) ? d : nullptr);
}

bool save_check_type(const save_type_t *t)
{
    bool good = save_is_set(t->described_count);

    for (uint32_t i = 0; good && i < t->described_count; i++)
        good = save_view(&t->described[i])
            && t->described[i].len <= UINT32_MAX;
    return (good);
}

bool save_is_named(const bridge_description_t *d, const char *name,
    uint32_t len)
{
    return (d->declaration.name_len == len
        && !memcmp((const char *)d + d->declaration.name, name, len));
}
