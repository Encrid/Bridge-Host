/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"

static bool skip_field(const net_field_t *f, reader_t *r)
{
    uint64_t value = 0;

    if (f->kind != NET_FIELD_BYTES)
        return (varint_get(r, &value));
    if (r->len - r->used < f->size)
        return (false);
    r->used += f->size;
    return (true);
}

static bool skip_delta(const net_layout_t *l, reader_t *r)
{
    uint64_t mask = 0;

    if (!varint_get(r, &mask) || !mask || mask >> (l->count - 1) >> 1)
        return (false);
    for (uint32_t i = 0; i < l->count; i++)
        if (mask >> i & 1 && !skip_field(&l->fields[i], r))
            return (false);
    return (true);
}

int client_varints(const net_client_t *c, take_t *k, uint64_t *base,
    uint64_t *mask)
{
    if (!varint_get(&k->r, base) || !varint_get(&k->r, mask))
        return (client_refuse(k, "it ends inside a varint"));
    if (*mask >> c->s.types)
        return (client_refuse(k, "mask %llu names a type past type %u",
            (unsigned long long)*mask, c->s.types - 1));
    if (*base >= k->step)
        return (client_refuse(k, "base step %llu is not before step %llu",
            (unsigned long long)*base, (unsigned long long)k->step));
    return (0);
}

int client_skip(net_client_t *c, take_t *k)
{
    uint64_t base = 0;
    uint64_t mask = 0;

    if (client_varints(c, k, &base, &mask))
        return (NET_REFUSED);
    for (uint32_t t = 0; t < c->s.types; t++)
        if (mask >> t & 1 && !skip_delta(&c->s.kinds[t].layout, &k->r))
            return (client_refuse(k, "type %u holds a bad delta", t));
    return (0);
}
