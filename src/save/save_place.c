/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

bool save_is_wanted(const save_source_t *s, uint64_t id)
{
    uint32_t i = 0;

    if (!s->only)
        return (true);
    while (id && i < s->only_count && s->only[i] != id)
        i++;
    return (id && i < s->only_count);
}

int save_compare_ids(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a;
    uint64_t y = *(const uint64_t *)b;

    return ((x > y) - (x < y));
}

uint32_t save_get_place(const save_plan_t *p, uint64_t id)
{
    uint32_t low = 0;
    uint32_t high = p->id_count;
    uint32_t mid;

    if (!id)
        return (SAVE_SINGLETON);
    while (low < high) {
        mid = low + (high - low) / 2;
        if (p->ids[mid] < id)
            low = mid + 1;
        else
            high = mid;
    }
    return (low);
}

void save_plan_free(save_plan_t *p)
{
    free(p->order);
    free(p->ids);
    free(p->pairs);
}
