/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "save.h"

static bool is_after(const save_plan_t *p, uint32_t a, uint32_t b)
{
    const save_source_t *s = p->s;
    const bridge_description_t *x = s->get_type(s->ud, a)->described[0].at;
    const bridge_description_t *y = s->get_type(s->ud, b)->described[0].at;
    uint32_t len = x->declaration.name_len < y->declaration.name_len
        ? x->declaration.name_len : y->declaration.name_len;
    int order = memcmp((const char *)x + x->declaration.name,
        (const char *)y + y->declaration.name, len);

    if (order)
        return (order > 0);
    return (x->declaration.name_len > y->declaration.name_len);
}

static void order_types(save_plan_t *p)
{
    uint32_t j;

    for (uint32_t i = 0; i < p->types; i++) {
        j = i;
        while (j > 0 && is_after(p, p->order[j - 1], i)) {
            p->order[j] = p->order[j - 1];
            j--;
        }
        p->order[j] = i;
    }
}

static void add_rows(save_plan_t *p, const save_source_t *s, uint32_t type,
    uint32_t *kept)
{
    uint64_t id;

    for (uint32_t r = 0; r < s->count_rows(s->ud, type); r++) {
        id = s->get_row(s->ud, type, r).id;
        if (id && save_is_wanted(s, id))
            p->ids[(*kept)++] = id;
    }
}

static bool take_ids(save_plan_t *p, const save_source_t *s)
{
    uint32_t total = 0;
    uint32_t kept = 0;

    for (uint32_t t = 0; t < p->types; t++)
        if (!save_add_rows(&total, s->count_rows(s->ud, t)))
            return (false);
    p->ids = malloc(((size_t)total + 1) * sizeof(*p->ids));
    p->pairs = malloc(((size_t)total + 1) * sizeof(*p->pairs));
    for (uint32_t t = 0; p->ids && t < p->types; t++)
        add_rows(p, s, t, &kept);
    if (p->ids)
        qsort(p->ids, kept, sizeof(*p->ids), save_compare_ids);
    for (uint32_t i = 0; i < kept; i++)
        if (!p->id_count || p->ids[p->id_count - 1] != p->ids[i])
            p->ids[p->id_count++] = p->ids[i];
    return (p->ids && p->pairs);
}

bool save_plan_take(save_plan_t *p, const save_source_t *s)
{
    *p = (save_plan_t){ s, nullptr, nullptr, nullptr, nullptr,
        s->count_types(s->ud), 0 };
    if (!save_plan_check(p))
        return (false);
    p->order = malloc(((size_t)p->types + 1) * sizeof(*p->order));
    if (!p->order || !take_ids(p, s))
        return (false);
    order_types(p);
    return (true);
}
