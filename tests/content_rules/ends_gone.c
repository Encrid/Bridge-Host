/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>
#include <stdio.h>
#include <string.h>

#include "ends.h"

bool ends_is_late(const ends_file_t *f)
{
    const ends_t *g = ends_get();

    return (g->clock - f->went >= g->gone * 1'000'000ULL);
}

void ends_take_away(ends_file_t *f, uint32_t at)
{
    if (f->there) {
        f->was = f->has;
        f->went = ends_get()->clock;
        f->told = 0;
        f->gave = f->given;
        f->undone = !ends_get_holder(at);
    }
    f->has = (ends_bytes_t){};
    f->there = false;
    f->given = false;
}

bool ends_come_back(ends_file_t *f, uint32_t at)
{
    ends_t *g = ends_get();
    const bool same = !memcmp(&f->has, &f->was, sizeof(f->has));

    if (f->undone || !ends_get_holder(at))
        return (false);
    g->reach[same ? REACH_SAME : REACH_SWAPPED]++;
    return (same && f->gave);
}

void ends_check_gone(void)
{
    ends_t *g = ends_get();
    const ends_file_t *f = g->files;
    uint32_t missing = 0;

    for (uint32_t i = 0; i < ENDS_FILES; i++, f++) {
        if (f->there || f->undone || !ends_get_holder(i))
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
