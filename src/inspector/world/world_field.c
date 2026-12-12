/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static const uint8_t SIZES[] = { 0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 0, 0,
    8, 0, 8, 8, 8 };

int32_t world_field_type(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, world_type_t *sub)
{
    char name[WORLD_NAME_MOST] = "";
    const char *text = world_text(t, f->type, f->type_len);
    int32_t code = 0;

    if (!text || !f->type_len || f->type_len >= WORLD_NAME_MOST)
        return (world_bad(wd));
    memcpy(name, text, f->type_len);
    code = world_describe(wd, name, 0, sub);
    return (code > 0 ? world_bad(wd) : code);
}

static int32_t put_element(world_t *wd, const world_item_t *item,
    const uint8_t *at)
{
    int32_t code = 0;

    if (!item->sub.d)
        return (world_put_scalar(wd, item->f->kind, at));
    wd->depth++;
    code = world_put_value(wd, &item->sub, at);
    wd->depth--;
    return (code);
}

static int32_t put_items(world_t *wd, const world_item_t *item,
    const uint8_t *at)
{
    int32_t code = 0;

    if (item->f->kind == BRIDGE_FIELD_CHAR) {
        json_put_bytes(wd->call->w, (const char *)at,
            strnlen((const char *)at, item->f->count));
        return (0);
    }
    json_put_text(wd->call->w, "[");
    for (uint32_t i = 0; !code && i < item->f->count; i++) {
        json_put_text(wd->call->w, i ? "," : "");
        code = put_element(wd, item, at + (size_t)i * item->size);
    }
    json_put_text(wd->call->w, "]");
    return (code);
}

static bool is_declared(enum bridge_field_kind kind)
{
    return (kind == BRIDGE_FIELD_ENUM || kind == BRIDGE_FIELD_BITMASK
        || kind == BRIDGE_FIELD_STRUCT);
}

int32_t world_put_field(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, const uint8_t *value)
{
    world_item_t item = { f, {}, 0, 0 };
    uint32_t used = wd->used;
    int32_t code = 0;

    if (f->kind == BRIDGE_FIELD_LIST)
        return (world_put_list(wd, t, f, value));
    if ((uint32_t)f->kind - 1 >= BRIDGE_FIELD_REF_CASCADE)
        return (world_bad(wd));
    if (is_declared(f->kind))
        code = world_field_type(wd, t, f, &item.sub);
    item.size = item.sub.d ? item.sub.d->declaration.size : SIZES[f->kind];
    if (!code && (uint64_t)f->offset + (uint64_t)item.size
        * (f->count ? f->count : 1) > t->d->declaration.size)
        code = world_bad(wd);
    if (!code && f->count)
        code = put_items(wd, &item, value + f->offset);
    else if (!code)
        code = put_element(wd, &item, value + f->offset);
    wd->used = used;
    return (code);
}
