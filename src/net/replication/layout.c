/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>

#include "replication.h"

static bool check_size(const net_field_t *f)
{
    if (f->kind == NET_FIELD_INT)
        return (f->size == 1 || f->size == 2 || f->size == 4 || f->size == 8);
    if (f->kind == NET_FIELD_FLOAT)
        return ((f->size == 4 || f->size == 8) && f->scale > 0.0
            && f->scale < INFINITY);
    return (f->kind == NET_FIELD_BYTES && f->size > 0);
}

static bool check_field(const net_layout_t *l, uint32_t i, uint32_t from,
    char *why)
{
    const net_field_t *f = &l->fields[i];

    if (!check_size(f))
        snprintf(why, NET_WHY_MOST, "field %u: kind %u of %u bytes, scale %g",
            i, f->kind, f->size, f->scale);
    else if (f->offset < from || f->size > l->size
        || f->offset > l->size - f->size)
        snprintf(why, NET_WHY_MOST, "field %u: bytes %u to %u, out of order "
            "or past %u", i, f->offset, f->offset + f->size, l->size);
    else
        return (true);
    return (false);
}

static bool check_blend(const net_field_t *f, uint32_t i, char *why)
{
    if (f->blend <= (f->kind == NET_FIELD_FLOAT))
        return (true);
    snprintf(why, NET_WHY_MOST, "field %u: blend %u: 1 only for a float, "
        "else 0", i, f->blend);
    return (false);
}

int net_layout_check(const net_layout_t *l, char *why)
{
    uint32_t from = 0;

    if (!l->count || l->count > NET_FIELDS_MOST) {
        snprintf(why, NET_WHY_MOST, "count is %u: from 1 to %u", l->count,
            NET_FIELDS_MOST);
        return (NET_REFUSED);
    }
    for (uint32_t i = 0; i < l->count; i++) {
        if (!check_field(l, i, from, why)
            || !check_blend(&l->fields[i], i, why))
            return (NET_REFUSED);
        from = l->fields[i].offset + l->fields[i].size;
    }
    return (0);
}

size_t net_delta_most(const net_layout_t *l)
{
    size_t most = VARINT_MOST;

    for (uint32_t i = 0; i < l->count; i++)
        most += l->fields[i].kind == NET_FIELD_BYTES ? l->fields[i].size
            : VARINT_MOST;
    return (most);
}
