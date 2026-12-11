/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

int64_t world_read_int(const uint8_t *at, uint32_t size, bool sign)
{
    uint64_t value = 0;
    uint32_t shift = 64 - 8 * size;

    memcpy(&value, at, size);
    if (!sign)
        return ((int64_t)value);
    return ((int64_t)(value << shift) >> shift);
}

static int32_t put_text(world_t *wd, const uint8_t *at)
{
    inspector_t *in = wd->call->in;
    bridge_text_t text = {};
    const char *bytes = nullptr;
    int found = 0;

    memcpy(&text, at, sizeof(text));
    found = in->source.read_text(in->source.ud, text.at, text.len, &bytes);
    if (found < 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused a text"));
    if (found)
        json_put_bytes(wd->call->w, bytes, text.len);
    else
        json_put_text(wd->call->w, "null");
    return (0);
}

static void put_real(json_writer_t *w, bool single, const uint8_t *at)
{
    float small = 0.0F;
    double big = 0.0;

    if (single) {
        memcpy(&small, at, sizeof(small));
        json_put_float(w, small, 9);
    } else {
        memcpy(&big, at, sizeof(big));
        json_put_float(w, big, 17);
    }
}

static void put_number(json_writer_t *w, enum bridge_field_kind kind,
    const uint8_t *at)
{
    const uint8_t sizes[] = { 1, 1, 2, 2, 4, 4, 8, 8 };
    uint32_t n = kind - BRIDGE_FIELD_INT8;

    if (kind == BRIDGE_FIELD_FLOAT || kind == BRIDGE_FIELD_DOUBLE)
        put_real(w, kind == BRIDGE_FIELD_FLOAT, at);
    else if (n % 2)
        json_put_uint(w, (uint64_t)world_read_int(at, sizes[n], false));
    else
        json_put_int(w, world_read_int(at, sizes[n], true));
}

int32_t world_put_scalar(world_t *wd, enum bridge_field_kind kind,
    const uint8_t *at)
{
    kind = kind >= BRIDGE_FIELD_REF_KEEP ? BRIDGE_FIELD_UINT64 : kind;
    if (kind == BRIDGE_FIELD_TEXT)
        return (put_text(wd, at));
    if (kind == BRIDGE_FIELD_BOOL)
        json_put_text(wd->call->w, *at ? "true" : "false");
    else if (kind == BRIDGE_FIELD_CHAR)
        json_put_bytes(wd->call->w, (const char *)at, 1);
    else
        put_number(wd->call->w, kind, at);
    return (0);
}
