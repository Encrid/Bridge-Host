/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>

#include "replication.h"

#if defined(BH_TEST_CUT_OVERLAP) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_OVERLAP is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_OVERLAP
constexpr bool CUT_OVERLAP = true;
#else
constexpr bool CUT_OVERLAP = false;
#endif
#if defined(BH_TEST_CUT_INF_SCALE) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_INF_SCALE is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_INF_SCALE
constexpr bool CUT_INF_SCALE = true;
#else
constexpr bool CUT_INF_SCALE = false;
#endif

static bool check_size(const net_field_t *f)
{
    if (f->kind == NET_FIELD_INT)
        return (f->size == 1 || f->size == 2 || f->size == 4 || f->size == 8);
    if (f->kind == NET_FIELD_FLOAT)
        return ((f->size == 4 || f->size == 8) && f->scale > 0.0
            && (CUT_INF_SCALE || f->scale < INFINITY));
    return (f->kind == NET_FIELD_BYTES && f->size > 0);
}

static bool check_field(const net_layout_t *l, uint32_t i, uint32_t from,
    char *why)
{
    const net_field_t *f = &l->fields[i];

    if (!check_size(f))
        snprintf(why, NET_WHY_MOST, "field %u: kind %u of %u bytes, scale %g",
            i, f->kind, f->size, f->scale);
    else if ((!CUT_OVERLAP && f->offset < from) || f->size > l->size
        || f->offset > l->size - f->size)
        snprintf(why, NET_WHY_MOST, "field %u: bytes %u to %u, out of order "
            "or past %u", i, f->offset, f->offset + f->size, l->size);
    else
        return (true);
    return (false);
}

static bool check_blend(const net_layout_t *l, uint32_t i, char *why)
{
    const net_field_t *f = &l->fields[i];
    const uint32_t width = f->blend == NET_BLEND_QUATERNION ? 4 : 1;
    bool good = f->blend <= NET_BLEND_QUATERNION && i + width <= l->count;

    for (uint32_t k = 0; good && f->blend && k < width; k++)
        good = f[k].kind == NET_FIELD_FLOAT && f[k].size == f->size
            && f[k].offset == f->offset + k * f->size && (!k || !f[k].blend);
    if (good)
        return (true);
    snprintf(why, NET_WHY_MOST, "field %u: blend %u: 1 or 2 on a float, 3 on "
        "the first of 4 adjacent floats of one size, else 0", i, f->blend);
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
            || !check_blend(l, i, why))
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
