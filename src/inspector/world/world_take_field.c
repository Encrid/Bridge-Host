/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "world.h"

static const uint8_t SIZES[] = { 0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 0, 0,
    8, 0, 8, 8, 8, 8 };
static const uint8_t TAKES[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2,
    0, 2, 1, 0, 0, 0 };
constexpr uint8_t DECLARED = 2;
constexpr uint32_t REAL_MOST = 64;

bool world_is_field(const world_t *wd, const world_type_t *t,
    const bridge_field_t *f, uint32_t key)
{
    const json_token_t *k = &wd->call->r->tokens[key];
    const char *name = world_text(t, f->name, f->name_len);

    return (name && k->len == f->name_len
        && !memcmp(wd->call->r->text + k->start, name, k->len));
}

static int32_t take_item(world_t *wd, const world_item_t *item,
    int32_t token, uint8_t *out)
{
    int32_t code = 0;

    if (wd->call->r->tokens[token].kind == JSON_NULL)
        return (0);
    if (!item->sub.d)
        return (world_take_scalar(wd, item->f->kind, token, out));
    wd->depth++;
    code = world_take_value(wd, &item->sub, token, out);
    wd->depth--;
    return (code);
}

static int32_t take_items(world_t *wd, const world_item_t *item,
    int32_t token, uint8_t *out)
{
    const json_token_t *a = &wd->call->r->tokens[token];
    uint32_t at = (uint32_t)token + 1;
    int32_t code = 0;

    if (item->f->kind == BRIDGE_FIELD_CHAR && a->kind == JSON_STRING
        && a->len <= item->f->count
        && !memchr(wd->call->r->text + a->start, '\\', a->len)) {
        world_clear(out, item->f->count, 1);
        memcpy(out, wd->call->r->text + a->start, a->len);
        return (0);
    }
    if (a->kind != JSON_ARRAY || a->size > item->f->count)
        return (world_misfit(wd));
    world_clear(out, item->f->count, item->size);
    for (uint32_t i = 0; !code && i < a->size; i++) {
        code = take_item(wd, item, (int32_t)at, out + (size_t)i * item->size);
        at = wd->call->r->tokens[at].next;
    }
    return (code);
}

int32_t world_take_field(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, int32_t token)
{
    world_item_t item = { f, {}, 0, f->kind };
    uint32_t used = wd->used;
    int32_t code = 0;

    if ((uint32_t)f->kind - 1 >= BRIDGE_FIELD_LIST)
        return (world_bad(wd));
    if (!TAKES[f->kind])
        return (world_misfit(wd));
    if (TAKES[f->kind] == DECLARED)
        code = world_field_type(wd, t, f, &item.sub);
    item.size = item.sub.d ? item.sub.d->declaration.size : SIZES[f->kind];
    if (!code && (uint64_t)f->offset + (uint64_t)item.size
        * (f->count ? f->count : 1) > t->d->declaration.size)
        code = world_bad(wd);
    if (!code)
        code = (f->count ? take_items : take_item)(wd, &item, token,
            wd->out + f->offset);
    wd->used = used;
    return (code);
}

int32_t world_take_real(world_t *wd, enum bridge_field_kind kind,
    int32_t token, uint8_t *out)
{
    const json_token_t *s = &wd->call->r->tokens[token];
    char text[REAL_MOST] = "";
    double wide = 0;
    float real = 0;

    if (s->kind != JSON_NUMBER || s->len >= REAL_MOST)
        return (world_misfit(wd));
    memcpy(text, wd->call->r->text + s->start, s->len);
    wide = strtod(text, nullptr);
    real = (float)wide;
    if (!__builtin_isfinite(wide)
        || (kind == BRIDGE_FIELD_FLOAT && !__builtin_isfinite(real)))
        return (world_misfit(wd));
    if (kind == BRIDGE_FIELD_FLOAT)
        memcpy(out, &real, sizeof(real));
    else
        memcpy(out, &wide, sizeof(wide));
    return (0);
}
