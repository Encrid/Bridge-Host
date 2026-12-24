/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"

bool ends_is_late(const ends_file_t *f)
{
    const ends_t *g = ends_get();

    return (!f->unmet && g->clock - f->went >= g->gone * 1'000'000ULL);
}

void ends_take_away(ends_file_t *f, uint32_t at)
{
    if (f->there)
        f->was = f->has;
    if (f->there && !(f->unseen && f->undone)) {
        f->unmet = true;
        f->told = 0;
        f->undone = !ends_get_holder(at);
    }
    f->has = (ends_bytes_t){};
    f->there = false;
    f->given = false;
}

void ends_come_back(const ends_file_t *f, uint32_t at)
{
    const bool same = !memcmp(&f->has, &f->was, sizeof(f->has));

    if (!f->undone && ends_get_holder(at))
        ends_get()->reach[same ? REACH_SAME : REACH_SWAPPED]++;
}

void ends_check_gone(void)
{
    ends_t *g = ends_get();
    const ends_file_t *f = g->files;
    uint32_t missing = 0;

    for (uint32_t i = 0; i < ENDS_FILES; i++, f++) {
        if (f->there || f->undone || f->unmet || !ends_get_holder(i))
            continue;
        if (ends_is_late(f))
            ends_fail("a loaded module whose file went is not unloaded");
        if (f->told != 1)
            ends_fail("a missing file is not told 1 time");
        missing++;
    }
    g->reach[REACH_PAIR] += missing > 1;
}

uint64_t ends_draw_step(void)
{
    const uint64_t gone = ends_get()->gone * 1'000'000ULL;
    const uint64_t steps[] = { 0, 1, gone / 2, gone - !!gone, gone, gone + 1 };

    return (steps[ends_pick(6)]);
}
