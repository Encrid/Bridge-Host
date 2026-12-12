/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static const char *const GIVEN[] = { "bool", "char", "int8_t", "uint8_t",
    "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t",
    "float", "double" };
static const uint8_t GIVEN_SIZES[] = { 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8 };
constexpr uint32_t GIVEN_COUNT = sizeof(GIVEN) / sizeof(GIVEN[0]);
constexpr uint32_t HEAD = sizeof(bridge_items_t);

static int32_t take_item(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, world_item_t *item)
{
    char name[WORLD_NAME_MOST] = "";
    const char *text = world_text(t, f->type, f->type_len);
    uint32_t k = 0;
    int32_t code = 0;

    if (!f->type_len || f->type_len >= WORLD_NAME_MOST || !text || !f->count)
        return (world_bad(wd));
    memcpy(name, text, f->type_len);
    while (k < GIVEN_COUNT && strcmp(name, GIVEN[k]))
        k++;
    item->size = k < GIVEN_COUNT ? GIVEN_SIZES[k] : 0;
    item->kind = k + BRIDGE_FIELD_BOOL;
    if (k == GIVEN_COUNT)
        code = world_describe(wd, name, 0, &item->sub);
    item->size = item->sub.d ? item->sub.d->declaration.size : item->size;
    return (code > 0 ? world_bad(wd) : code);
}

static int32_t put_item(world_t *wd, const world_item_t *item,
    const uint8_t *at)
{
    int32_t code = 0;

    if (!item->sub.d)
        return (world_put_scalar(wd, item->kind, at));
    wd->depth++;
    code = world_put_value(wd, &item->sub, at);
    wd->depth--;
    return (code);
}

static int32_t put_items(world_t *wd, const world_item_t *item,
    const world_list_t *l)
{
    json_writer_t *w = wd->call->w;
    int32_t code = 0;

    json_put_text(w, "{\"count\":");
    json_put_int(w, l->count);
    json_put_text(w, ",\"room\":");
    json_put_uint(w, l->room);
    json_put_text(w, ",\"items\":[");
    for (int64_t i = 0; !code && i < l->count; i++) {
        json_put_text(w, i ? "," : "");
        code = put_item(wd, item, (const uint8_t *)l->items
            + (size_t)i * item->size);
    }
    json_put_text(w, code ? "" : "]}");
    return (code);
}

int64_t world_read_list(world_t *wd, const uint8_t *head, world_list_t *out)
{
    inspector_t *in = wd->call->in;
    bridge_list_ref_t ref = { wd->of.id, wd->of.type,
        (uint32_t)(head - wd->base) };

    out->count = in->source.read_list(in->source.ud, ref, &out->items,
        &out->room);
    return (out->count);
}

int32_t world_put_list(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, const uint8_t *value)
{
    world_item_t item = { f, {}, 0, 0 };
    world_list_t l = {};
    uint32_t used = wd->used;
    int32_t code = take_item(wd, t, f, &item);

    if (!code && (uint64_t)f->offset + HEAD + (uint64_t)item.size * f->count
        > t->d->declaration.size)
        code = world_bad(wd);
    if (!code && world_read_list(wd, value + f->offset, &l) < 0)
        code = rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused a list");
    if (!code)
        code = put_items(wd, &item, &l);
    wd->used = used;
    return (code);
}
