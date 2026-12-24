/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

#if defined(BH_TEST_CUT_LISTS) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_LISTS is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_LISTS
constexpr bool CUT_LISTS = true;
#else
constexpr bool CUT_LISTS = false;
#endif

static bool map_head(save_load_t *l, const save_type_in_t *t,
    const bridge_relay_t *r, uint32_t i)
{
    const bridge_items_t one = { 0, 1 };
    const uint32_t *now = l->heads;
    bridge_items_t h = {};

    memset(l->old, 0, t->size);
    memcpy(l->old + l->texts[SAVE_HEAD_WORDS * i], &one, sizeof(one));
    if (l->t->relay(l->t->ud, r) < 0)
        return (false);
    for (uint32_t j = 0; j < t->head_count; j++) {
        memcpy(&h, l->value + now[0], sizeof(h));
        if (h.count == one.count && !CUT_LISTS)
            l->from[j] = i;
        now += SAVE_HEAD_WORDS;
    }
    return (true);
}

bool save_map_heads(save_load_t *l, const save_type_in_t *t)
{
    const bridge_relay_t r = { t->type.described, t->type.described_count,
        t->size, l->old, { l->value, t->world_size }, {} };
    bool good = true;

    for (uint32_t j = 0; j < t->head_count; j++)
        l->from[j] = SAVE_NONE;
    for (uint32_t i = 0; good && t->head_count && i < t->text_count; i++)
        good = map_head(l, t, &r, i);
    return (good);
}
