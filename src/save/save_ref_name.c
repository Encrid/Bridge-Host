/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "save.h"

static const bridge_description_t *find_sub(const save_type_t *t,
    const bridge_description_t *d, const bridge_field_t *f)
{
    uint32_t i = 0;

    while (!save_is_named(t->described[i].at, (const char *)d + f->type,
        f->type_len))
        i++;
    return (t->described[i].at);
}

static uint64_t width_of(const save_type_t *t, const bridge_description_t *d,
    const bridge_field_t *f, const bridge_description_t **sub)
{
    *sub = f->kind == BRIDGE_FIELD_STRUCT ? find_sub(t, d, f) : nullptr;
    if (*sub)
        return ((*sub)->declaration.size);
    return ((uint32_t)f->kind - BRIDGE_FIELD_REF_KEEP
        <= BRIDGE_FIELD_REF_CASCADE - BRIDGE_FIELD_REF_KEEP ? SAVE_REF_WIDTH
        : 0);
}

static bool holds(const bridge_field_t *f, uint64_t width, uint64_t at,
    uint64_t *inside)
{
    uint64_t items = f->count ? f->count : 1;

    if (!width || at - f->offset >= items * width)
        return (false);
    *inside = (at - f->offset) % width;
    return (true);
}

static void name_at(const save_type_t *t, const bridge_description_t *d,
    uint64_t at, char *out)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    const bridge_description_t *sub = nullptr;
    uint64_t inside = 0;
    size_t used = strlen(out);
    uint32_t i = 0;

    while (i < d->field_count && !holds(f, width_of(t, d, f, &sub), at,
        &inside)) {
        i++;
        f++;
    }
    if (i == d->field_count)
        return;
    snprintf(out + used, SAVE_LOST_MOST - used, ".%.*s", (int)f->name_len,
        (const char *)d + f->name);
    if (sub)
        name_at(t, sub, inside, out);
}

void save_name_ref(const save_type_t *t, uint64_t at, char *out)
{
    const bridge_description_t *d = t->described[0].at;

    snprintf(out, SAVE_LOST_MOST, "%.*s", (int)d->declaration.name_len,
        (const char *)d + d->declaration.name);
    name_at(t, d, at, out);
}
