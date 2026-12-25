/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

#if defined(BH_TEST_CUT_NAME_LONG) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_NAME_LONG is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_NAME_LONG
constexpr uint32_t NAME_LAST = WORLD_NAME_MOST;
#else
constexpr uint32_t NAME_LAST = WORLD_NAME_MOST - 1;
#endif

static const char *const KINDS[] = { "", "struct", "enum", "bitmask", "tag" };
static const char *const STORAGES[] = { "", "table", "sparse_set", "toggle",
    "direct_indexed", "singleton", "message" };

int32_t world_get_name(rpc_call_t *call, char *name)
{
    int32_t token = json_find(call->r, call->params, "name");
    const json_token_t *t = token < 0 ? nullptr : &call->r->tokens[token];
    const char *text = t ? call->r->text + t->start : nullptr;
    bool good = t && t->kind == JSON_STRING
        && t->len - 1 < NAME_LAST;
    uint32_t len = 0;

    if (!good || memchr(text, '\\', t->len))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "name is a string of 1 to 127 bytes, with no escape"));
    len = t->len < WORLD_NAME_MOST ? t->len : WORLD_NAME_MOST - 1;
    memcpy(name, text, len);
    name[len] = '\0';
    return (0);
}

int32_t world_get_id(rpc_call_t *call, uint64_t *id)
{
    int32_t token = json_find(call->r, call->params, "id");

    if (token < 0 || json_get_u64(call->r, token, id))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "id is a whole number of 64 bits"));
    return (0);
}

bool world_in_cells(enum bridge_storage storage)
{
    return (storage != BRIDGE_TABLE && storage != BRIDGE_TOGGLE
        && storage != BRIDGE_MESSAGE);
}

void world_put_on(json_writer_t *w, const uint64_t *bits, uint32_t row)
{
    if (bits)
        json_put_text(w, bits[row / 64] >> row % 64 & 1 ? ",\"on\":true"
            : ",\"on\":false");
}

void world_put_head(json_writer_t *w, const world_type_t *t)
{
    const bridge_declared_t *d = &t->d->declaration;

    json_put_text(w, "\"name\":");
    json_put_bytes(w, world_text(t, d->name, d->name_len), d->name_len);
    json_put_text(w, ",\"kind\":");
    json_put_string(w, d->kind < 5 ? KINDS[d->kind] : nullptr);
    json_put_text(w, ",\"size\":");
    json_put_uint(w, d->size);
    json_put_text(w, ",\"align\":");
    json_put_uint(w, d->align);
    json_put_text(w, ",\"storage\":");
    json_put_string(w, d->storage < 7 ? STORAGES[d->storage] : nullptr);
}
