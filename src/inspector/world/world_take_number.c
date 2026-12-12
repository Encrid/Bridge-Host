/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static const uint8_t SIZES[] = { 0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8 };

static bool take_flag(const world_t *wd, enum bridge_field_kind kind,
    const json_token_t *s, uint8_t *out)
{
    bool flag = kind == BRIDGE_FIELD_BOOL
        && (s->kind == JSON_TRUE || s->kind == JSON_FALSE);
    bool one = kind == BRIDGE_FIELD_CHAR && s->kind == JSON_STRING
        && s->len == 1;

    if (flag)
        *out = s->kind == JSON_TRUE;
    if (one)
        *out = (uint8_t)wd->call->r->text[s->start];
    return (flag || one);
}

int32_t world_take_scalar(world_t *wd, enum bridge_field_kind kind,
    int32_t token, uint8_t *out)
{
    int64_t value = 0;
    int32_t code = 0;

    if (take_flag(wd, kind, &wd->call->r->tokens[token], out))
        return (0);
    if (kind == BRIDGE_FIELD_FLOAT || kind == BRIDGE_FIELD_DOUBLE)
        return (world_take_real(wd, kind, token, out));
    if (kind < BRIDGE_FIELD_INT8)
        return (world_misfit(wd));
    if (kind == BRIDGE_FIELD_REF_KEEP || kind == BRIDGE_FIELD_UINT64)
        return (world_take_u64(wd, token, out));
    code = world_take_int(wd, token, (uint32_t)SIZES[kind]
        | (kind % 2 ? 0 : WORLD_UNSIGNED), &value);
    if (!code)
        memcpy(out, &value, SIZES[kind]);
    return (code);
}

int32_t world_take_int(world_t *wd, int32_t token, uint32_t size,
    int64_t *value)
{
    const json_token_t *s = &wd->call->r->tokens[token];
    const char *text = wd->call->r->text + s->start;
    uint32_t bits = 8 * (size & 15);
    bool minus = s->kind == JSON_NUMBER && *text == '-';
    uint64_t most = (size & WORLD_UNSIGNED) || ((size & WORLD_EITHER)
        && !minus) ? UINT64_MAX >> (64 - bits) : 1ULL << (bits - 1);
    uint64_t u = 0;

    if (s->kind != JSON_NUMBER || (minus && (size & WORLD_UNSIGNED)))
        return (world_misfit(wd));
    for (uint32_t i = minus; i < s->len; i++) {
        if (text[i] < '0' || text[i] > '9'
            || u > (UINT64_MAX - (uint64_t)(text[i] - '0')) / 10)
            return (world_misfit(wd));
        u = u * 10 + (uint64_t)(text[i] - '0');
    }
    if (u > most - !(minus || (size & (WORLD_UNSIGNED | WORLD_EITHER))))
        return (world_misfit(wd));
    *value = minus ? (int64_t)(0 - u) : (int64_t)u;
    return (0);
}

int32_t world_take_u64(world_t *wd, int32_t token, uint8_t *out)
{
    uint64_t value = 0;

    if (json_get_u64(wd->call->r, token, &value))
        return (world_misfit(wd));
    memcpy(out, &value, sizeof(value));
    return (0);
}
