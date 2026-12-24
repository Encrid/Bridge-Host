/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "save.h"

#if defined(BH_TEST_CUT_ONLY) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_ONLY is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_ONLY
constexpr bool SAVE_ONLY_CHOSEN = false;
#else
constexpr bool SAVE_ONLY_CHOSEN = true;
#endif

bool save_is_wanted(const save_source_t *s, uint64_t id)
{
    uint32_t i = 0;

    if (!SAVE_ONLY_CHOSEN || !s->only)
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

bool save_plan_check(save_plan_t *p)
{
    const save_source_t *s = p->s;
    const save_type_t *t = nullptr;
    uint32_t most = 0;
    uint32_t count = 0;
    save_seen_t seen = {};
    save_seen_t refs = {};

    for (uint32_t i = 0; i < p->types; i++) {
        t = s->get_type(s->ud, i);
        count = save_check_type(t)
            ? save_list_fields(t, nullptr, &seen, SAVE_LISTS) : SAVE_NONE;
        if (count == SAVE_NONE || save_list_fields(t, nullptr, &refs,
            SAVE_REFS) == SAVE_NONE)
            return (false);
        most = count > most ? count : most;
    }
    p->texts = malloc(((size_t)most * SAVE_HEAD_WORDS + 2)
        * sizeof(*p->texts));
    return (p->texts != nullptr);
}

void save_plan_free(save_plan_t *p)
{
    free(p->order);
    free(p->ids);
    free(p->pairs);
    free(p->texts);
}
