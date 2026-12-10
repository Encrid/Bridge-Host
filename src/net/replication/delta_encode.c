/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replication.h"

static int differs(const net_field_t *f, const uint8_t *base,
    const uint8_t *now)
{
    uint64_t a = 0;
    uint64_t b = 0;

    if (f->kind == NET_FIELD_BYTES)
        return (memcmp(base + f->offset, now + f->offset, f->size) != 0);
    if (!field_code(f, base, &a) || !field_code(f, now, &b))
        return (NET_REFUSED);
    return (field_wrap(f, b - a) != 0);
}

static int64_t get_mask(const net_layout_t *l, const uint8_t *base,
    const uint8_t *now, uint64_t *mask)
{
    int one = 0;

    *mask = 0;
    for (uint32_t i = 0; i < l->count; i++) {
        one = differs(&l->fields[i], base, now);
        if (one < 0)
            return (NET_REFUSED);
        *mask |= (uint64_t)one << i;
    }
    return (0);
}

static size_t put_field(const net_field_t *f, const uint8_t *base,
    const uint8_t *now, uint8_t *out)
{
    uint64_t a = 0;
    uint64_t b = 0;

    if (f->kind == NET_FIELD_BYTES) {
        memcpy(out, now + f->offset, f->size);
        return (f->size);
    }
    (void)field_code(f, base, &a);
    (void)field_code(f, now, &b);
    return (varint_put(out, zigzag((int64_t)field_wrap(f, b - a))));
}

int64_t net_delta_encode(const net_layout_t *l, const void *base,
    const void *now, void *out)
{
    uint64_t mask = 0;
    size_t used = 0;

    if (get_mask(l, base, now, &mask))
        return (NET_REFUSED);
    if (!mask)
        return (0);
    used = varint_put(out, mask);
    for (uint32_t i = 0; i < l->count; i++)
        if (mask >> i & 1)
            used += put_field(&l->fields[i], base, now, (uint8_t *)out + used);
    return ((int64_t)used);
}
