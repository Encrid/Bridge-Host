/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

int32_t world_misfit(world_t *wd)
{
    return (rpc_refuse(wd->call, INSPECTOR_INVALID_PARAMS,
        "value does not fit the type"));
}

static int32_t take_constant(world_t *wd, const world_type_t *t,
    int32_t token, int64_t *value)
{
    const json_token_t *s = &wd->call->r->tokens[token];
    const bridge_constant_t *c = (const void *)(t->at + t->d->constants);
    const char *text = wd->call->r->text + s->start;

    if (s->kind != JSON_STRING)
        return (world_take_int(wd, token, t->d->declaration.size
            | WORLD_EITHER, value));
    for (uint32_t i = 0; i < t->d->constant_count; i++, c++) {
        if (!world_text(t, c->name, c->name_len))
            return (world_bad(wd));
        if (c->name_len == s->len && !memcmp(world_text(t, c->name,
            c->name_len), text, s->len)) {
            *value = c->value;
            return (0);
        }
    }
    return (world_misfit(wd));
}

static int32_t take_bits(world_t *wd, const world_type_t *t, int32_t token,
    uint8_t *out)
{
    const json_token_t *a = &wd->call->r->tokens[token];
    uint32_t at = (uint32_t)token + 1;
    int64_t all = 0;
    int64_t one = 0;
    int32_t code = 0;

    if (a->kind != JSON_ARRAY)
        return (world_misfit(wd));
    for (uint32_t i = 0; !code && i < a->size; i++) {
        code = take_constant(wd, t, (int32_t)at, &one);
        all |= one;
        at = wd->call->r->tokens[at].next;
    }
    if (!code)
        memcpy(out, &all, t->d->declaration.size);
    return (code);
}

static int32_t take_struct(world_t *wd, const world_type_t *t, int32_t token,
    uint8_t *out)
{
    const json_token_t *o = &wd->call->r->tokens[token];
    const bridge_field_t *f = (const void *)(t->at + t->d->fields);
    uint32_t at = (uint32_t)token + 1;
    uint32_t k = 0;
    int32_t code = 0;

    if (o->kind != JSON_OBJECT)
        return (world_misfit(wd));
    for (uint32_t i = 0; !code && i < o->size; i++) {
        k = 0;
        while (k < t->d->field_count && !world_is_field(wd, t, &f[k], at))
            k++;
        if (k == t->d->field_count)
            return (world_misfit(wd));
        wd->out = out;
        if (wd->call->r->tokens[at + 1].kind != JSON_NULL)
            code = world_take_field(wd, t, &f[k], (int32_t)at + 1);
        at = wd->call->r->tokens[at + 1].next;
    }
    return (code);
}

int32_t world_take_value(world_t *wd, const world_type_t *t, int32_t token,
    uint8_t *out)
{
    enum bridge_kind kind = t->d->declaration.kind;
    int64_t value = 0;
    int32_t code = 0;

    if (wd->depth >= WORLD_DEPTH_MOST)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "a type nests more than 8 types deep"));
    if (token < 0 || wd->call->r->tokens[token].kind == JSON_NULL)
        return (0);
    if (kind == BRIDGE_STRUCT)
        return (take_struct(wd, t, token, out));
    if ((kind != BRIDGE_ENUM && kind != BRIDGE_BITMASK)
        || !world_is_whole(t->d->declaration.size))
        return (world_bad(wd));
    if (kind == BRIDGE_BITMASK)
        return (take_bits(wd, t, token, out));
    code = take_constant(wd, t, token, &value);
    if (!code)
        memcpy(out, &value, t->d->declaration.size);
    return (code);
}
