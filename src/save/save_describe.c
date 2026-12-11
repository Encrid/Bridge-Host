/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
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
            && (uint32_t)f->kind - 1 < BRIDGE_FIELD_STRUCT;
    return (good);
}

static bool check(const bridge_description_t *d, uint64_t size)
{
    if (size < sizeof(*d) || d->fields % 4)
        return (false);
    return (in_room(d->fields, (uint64_t)d->field_count
        * sizeof(bridge_field_t), size) && in_room(d->declaration.name,
        d->declaration.name_len, size) && check_fields(d, size));
}

const bridge_description_t *save_describe(save_world_t *w, const char *name,
    uint32_t index)
{
    int64_t size = w->r.describe(w->r.ud, name, index, (bridge_buffer_t){});
    uint8_t *at = size > 0 ? malloc((size_t)size) : nullptr;
    bridge_buffer_t room = { at, (uint64_t)size };

    if (!at) {
        save_world_fail(w, size > 0 ? "no memory"
            : SAVE_BAD);
        return (nullptr);
    }
    if (w->r.describe(w->r.ud, name, index, room) == size
        && check((const void *)at, (uint64_t)size))
        return ((const void *)at);
    free(at);
    save_world_fail(w, SAVE_BAD);
    return (nullptr);
}

bool save_copy_text(const bridge_description_t *d, uint32_t at, uint32_t len,
    char *out)
{
    if (!len || len > SAVE_NAME_MOST)
        return (false);
    memcpy(out, (const char *)d + at, len);
    out[len] = '\0';
    return (true);
}
