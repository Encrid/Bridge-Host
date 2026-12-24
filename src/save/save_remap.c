/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "save.h"

#if defined(BH_TEST_CUT_REMAP) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_REMAP is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_REMAP
constexpr bool CUT_REMAP = true;
#else
constexpr bool CUT_REMAP = false;
#endif

static uint32_t find_place(const save_load_t *l, uint64_t id)
{
    uint32_t lo = 0;
    uint32_t hi = l->entity_count;
    uint32_t mid = 0;
    uint64_t at = 0;

    while (id && lo < hi) {
        mid = lo + (hi - lo) / 2;
        memcpy(&at, l->in.bytes + l->ids_at + (size_t)mid * sizeof(at),
            sizeof(at));
        if (at == id)
            return (mid);
        lo = at < id ? mid + 1 : lo;
        hi = at < id ? hi : mid;
    }
    return (SAVE_NONE);
}

static void note_cut(save_load_t *l, const save_type_in_t *t, uint32_t at)
{
    char path[SAVE_LOST_MOST] = "";
    char name[SAVE_LOST_MOST + 4] = "";
    size_t used = strlen(l->r->cut);

    l->r->cuts++;
    save_name_ref(l->t->get_type(l->t->ud, t->world), at, path);
    snprintf(name, sizeof(name), "%s'%s'", used ? ", " : "", path);
    if (!strstr(l->r->cut, name + (used ? 2 : 0)))
        snprintf(l->r->cut + used, SAVE_WHY_MOST - used, "%s", name);
}

void save_remap(save_load_t *l, const save_type_in_t *t)
{
    uint64_t id = 0;
    uint32_t place = 0;

    for (uint32_t i = 0; i < t->ref_count; i++) {
        memcpy(&id, l->value + l->refs[i], sizeof(id));
        place = find_place(l, id);
        if (id && place == SAVE_NONE)
            note_cut(l, t, l->refs[i]);
        if (place == SAVE_NONE)
            id = 0;
        else if (!CUT_REMAP)
            id = l->map[place];
        memcpy(l->value + l->refs[i], &id, sizeof(id));
    }
}

int save_count_refs(save_load_t *l, save_type_in_t *t)
{
    const save_type_t *w = l->t->get_type(l->t->ud, t->world);
    save_seen_t seen = {};

    t->ref_count = save_list_fields(w, nullptr, &seen, SAVE_REFS);
    if (t->ref_count == SAVE_NONE)
        return (save_fail(l, "the target gave a bad description of %.*s",
            (int)t->name_len, t->name));
    if (t->ref_count > l->ref_most)
        l->ref_most = t->ref_count;
    return (0);
}

void save_take_refs(save_load_t *l, save_type_in_t *t)
{
    const save_type_t *w = l->t->get_type(l->t->ud, t->world);
    save_seen_t seen = {};

    t->ref_count = save_list_fields(w, l->refs, &seen, SAVE_REFS);
}
