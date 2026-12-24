/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

static void check_unload(const ends_name_t *n, uint32_t id)
{
    ends_t *g = ends_get();
    const ends_file_t *f = &g->files[n->file];
    const bool again = n->asked && n->asked > f->came;

    if (n->mode != ENDS_LOADED || n->id != id)
        ends_fail("a module that is not loaded is unloaded");
    if (g->ending)
        return;
    if (f->there)
        ends_fail("a loaded module whose file stays is unloaded");
    else if (!ends_is_late(f))
        ends_fail("a module is unloaded before its file is gone for the time");
    if (again && n->asked > g->worked)
        ends_fail("a refused unload is asked again with no cause");
    g->reach[REACH_KEPT] += again;
    g->reach[REACH_EXACT] += g->gone && g->clock - f->went
        == g->gone * 1'000'000ULL;
}

int ends_unload(void *, const char *identity)
{
    ends_t *g = ends_get();
    ends_name_t *n = ends_name_of(identity);
    ends_file_t *f = &g->files[n->file];

    check_unload(n, ends_id_of(identity));
    if (!ends_refuses())
        return (n->mode = ENDS_FREE, 0);
    n->asked = g->now;
    f->gave = false;
    f->undone = true;
    if (g->ending)
        n->mode = ENDS_FREE;
    return (1);
}

static enum ends_reach get_reason(const ends_file_t *f, uint32_t id)
{
    if (ends_get()->ending)
        return (REACH_RUN);
    if (!f->there)
        return (REACH_GONE);
    return (f->given && f->has.id == id ? REACH_OTHER : REACH_CHANGED);
}

void ends_forget(void *, const char *identity)
{
    ends_t *g = ends_get();
    ends_name_t *n = ends_name_of(identity);
    const enum ends_reach why = get_reason(&g->files[n->file], n->id);

    if (n->mode != ENDS_REFUSED || n->id != ends_id_of(identity))
        ends_fail("a module that was not refused is forgotten");
    if (g->waits != ENDS_NONE)
        ends_fail("a refused module whose file stays is forgotten");
    if (why == REACH_OTHER)
        g->waits = (uint32_t)(n - g->names);
    g->reach[why]++;
    if (!g->mutant)
        n->mode = ENDS_FREE;
}

void ends_check_run(void)
{
    const ends_t *g = ends_get();

    for (uint32_t i = 0; i < ENDS_NAMES; i++)
        if (g->names[i].mode != ENDS_FREE)
            ends_fail("a module has no end at the end of the run");
}
