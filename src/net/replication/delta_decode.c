/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replication.h"

#if defined(BH_TEST_CUT_MASK) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_MASK is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_MASK
constexpr bool CUT_MASK = true;
#else
constexpr bool CUT_MASK = false;
#endif

static bool take_bytes(const net_field_t *f, uint8_t *state, reader_t *r,
    bool apply)
{
    if (r->len - r->used < f->size)
        return (false);
    if (apply)
        memcpy(state + f->offset, r->at + r->used, f->size);
    r->used += f->size;
    return (true);
}

static bool take_field(const net_field_t *f, uint8_t *state, reader_t *r,
    bool apply)
{
    uint64_t delta = 0;
    uint64_t code = 0;

    if (f->kind == NET_FIELD_BYTES)
        return (take_bytes(f, state, r, apply));
    if (!varint_get(r, &delta) || !field_code(f, state, &code))
        return (false);
    code += (uint64_t)unzigzag(delta);
    if (!field_fits(f, code))
        return (false);
    if (apply)
        field_store(f, state, code);
    return (true);
}

static bool take_mask(const net_layout_t *l, reader_t *r, uint64_t *mask)
{
    if (!varint_get(r, mask) || !*mask)
        return (false);
    return (CUT_MASK || l->count == 64 || !(*mask >> l->count));
}

static bool walk(const net_layout_t *l, uint8_t *state, reader_t *r,
    bool apply)
{
    uint64_t mask = 0;

    r->used = 0;
    if (!take_mask(l, r, &mask))
        return (false);
    for (uint32_t i = 0; i < l->count; i++)
        if (mask >> i & 1 && !take_field(&l->fields[i], state, r, apply))
            return (false);
    return (true);
}

int64_t net_delta_decode(const net_layout_t *l, void *state,
    const void *bytes, size_t len)
{
    reader_t r = { .at = bytes, .len = len };

    if (!walk(l, state, &r, false))
        return (NET_REFUSED);
    (void)walk(l, state, &r, true);
    return ((int64_t)r.used);
}
