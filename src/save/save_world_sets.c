/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

static uint32_t find_index(const save_world_t *w,
    const bridge_description_t *d, const bridge_field_t *f)
{
    for (uint32_t i = 0; i < w->type_count; i++)
        if (save_is_named(w->described[i].at, (const char *)d + f->type,
            f->type_len))
            return (i);
    return (SAVE_NONE);
}

static bool add_fields(save_world_t *w, uint32_t type, uint32_t *len,
    const bridge_description_t *d)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    uint32_t *list = w->marks + w->type_count;
    uint32_t at = 0;
    bool named = false;

    for (uint32_t k = 0; k < d->field_count; k++, f++) {
        named = f->kind == BRIDGE_FIELD_ENUM || f->kind == BRIDGE_FIELD_BITMASK
            || f->kind == BRIDGE_FIELD_STRUCT || (f->kind == BRIDGE_FIELD_LIST
            && !save_given_size((const char *)d + f->type, f->type_len));
        if (!named)
            continue;
        at = f->type_len ? find_index(w, d, f) : SAVE_NONE;
        if (at == SAVE_NONE)
            return (save_world_fail(w, SAVE_BAD));
        if (w->marks[at] == type + 1)
            continue;
        w->marks[at] = type + 1;
        list[(*len)++] = at;
    }
    return (true);
}

static uint32_t close_over(save_world_t *w, uint32_t type)
{
    uint32_t *list = w->marks + w->type_count;
    uint32_t len = 1;
    bool good = true;

    list[0] = type;
    w->marks[type] = type + 1;
    for (uint32_t j = 0; good && j < len; j++)
        good = add_fields(w, type, &len, w->described[list[j]].at);
    return (good ? len : SAVE_NONE);
}

static bool walk_sets(save_world_t *w)
{
    uint32_t *list = w->marks + w->type_count;
    uint32_t len = 0;
    uint32_t at = 0;

    for (uint32_t i = 0; i < w->type_count; i++) {
        len = close_over(w, i);
        if (len == SAVE_NONE)
            return (false);
        for (uint32_t m = 0; w->sets && m < len; m++)
            w->sets[at + m] = w->described[list[m]];
        if (w->types)
            w->types[i] = (save_type_t){ w->sets + at, len, 0 };
        at += len;
    }
    w->set_count = at;
    return (true);
}

bool save_take_sets(save_world_t *w)
{
    if (!walk_sets(w))
        return (false);
    for (uint32_t i = 0; i < w->type_count; i++)
        w->marks[i] = 0;
    w->sets = calloc((size_t)w->set_count + 1, sizeof(*w->sets));
    w->types = calloc((size_t)w->type_count + 1, sizeof(*w->types));
    if (!w->sets || !w->types)
        return (save_world_fail(w, "no memory"));
    return (walk_sets(w));
}
