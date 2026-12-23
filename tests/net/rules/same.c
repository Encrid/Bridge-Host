/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules.h"

static bool float_code(const net_field_t *f, const uint8_t *state,
    int64_t *q)
{
    float small = 0.0F;
    double value = 0.0;

    if (f->size == 4) {
        memcpy(&small, state + f->offset, sizeof(small));
        value = small;
    } else
        memcpy(&value, state + f->offset, sizeof(value));
    return (!net_quantize(value, f->scale, q));
}

static bool field_same(const net_field_t *f, const uint8_t *a,
    const uint8_t *b)
{
    int64_t qa = 0;
    int64_t qb = 0;

    if (f->kind != NET_FIELD_FLOAT)
        return (!memcmp(a + f->offset, b + f->offset, f->size));
    return (float_code(f, a, &qa) && float_code(f, b, &qb) && qa == qb);
}

bool world_same(const net_layout_t *l, const uint8_t *a, const uint8_t *b,
    uint32_t *at)
{
    for (uint32_t i = 0; i < l->count; i++) {
        *at = i;
        if (!field_same(&l->fields[i], a, b))
            return (false);
    }
    return (true);
}
