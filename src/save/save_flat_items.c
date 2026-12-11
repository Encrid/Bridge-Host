/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "save.h"

static bool take_declared(save_flat_t *fl, const bridge_description_t *d,
    const bridge_field_t *f, save_field_t *sf)
{
    const bridge_description_t *sub = nullptr;
    uint32_t size = 0;

    if (!save_copy_text(d, f->type, f->type_len, fl->type))
        return (save_world_fail(fl->w, SAVE_BAD));
    sub = save_describe(fl->w, fl->type, 0);
    size = sub ? sub->declaration.size : 0;
    free((void *)sub);
    sf->width = size;
    if (sub && !save_is_width(f->kind, size))
        return (save_world_fail(fl->w, SAVE_BAD));
    return (sub != nullptr);
}

static bool fits(save_flat_t *fl, const save_field_t *sf)
{
    uint64_t width = sf->kind == BRIDGE_FIELD_TEXT ? SAVE_TEXT_WIDTH
        : save_get_width(sf);

    if (sf->offset + width * sf->count <= fl->size)
        return (true);
    return (save_world_fail(fl->w, SAVE_BAD));
}

static bool put_texts(save_flat_t *fl, const save_field_t *sf)
{
    save_field_t item = *sf;
    uint32_t len = fl->len;
    char index[16] = "";

    item.count = 1;
    for (uint32_t i = 0; i < sf->count; i++) {
        item.offset = sf->offset + i * SAVE_TEXT_WIDTH;
        snprintf(index, sizeof(index), "[%u]", i);
        if (strlen(index) > SAVE_NAME_MOST - len)
            return (save_world_fail(fl->w, "a path passes 255 bytes"));
        memcpy(fl->path + len, index, strlen(index) + 1);
        if (!fits(fl, &item))
            return (false);
        save_put_field(fl->w, &item, fl->path, nullptr);
    }
    return (true);
}

bool save_put_items(save_flat_t *fl, const bridge_description_t *d,
    const bridge_field_t *f)
{
    save_field_t sf = { nullptr, nullptr, (uint32_t)(fl->base + f->offset),
        f->count ? f->count : 1, f->kind, 0 };
    bool declared = f->kind == BRIDGE_FIELD_ENUM
        || f->kind == BRIDGE_FIELD_BITMASK;

    if (declared && !take_declared(fl, d, f, &sf))
        return (false);
    if (f->kind == BRIDGE_FIELD_TEXT && f->count > 1)
        return (put_texts(fl, &sf));
    if (!fits(fl, &sf))
        return (false);
    save_put_field(fl->w, &sf, fl->path, declared ? fl->type : nullptr);
    return (true);
}
