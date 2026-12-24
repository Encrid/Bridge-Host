/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "ends.h"

static void check_name(const ends_t *g, const ends_name_t *n)
{
    const ends_file_t *f = &g->files[n->file];

    if (n->mode == ENDS_REFUSED && (!f->there || f->id != n->id || !f->given))
        ends_fail("a refused module whose file went is not forgotten");
    if (n->mode == ENDS_LOADED && !f->there && !n->asked)
        ends_fail("a loaded module whose file went is not unloaded");
    if (n->mode == ENDS_LOADED && !f->there && n->asked < g->worked)
        ends_fail("a refused unload is not asked again");
}

static bool keeps_old(const ends_t *g, uint32_t file)
{
    for (uint32_t i = 0; i < ENDS_NAMES; i++)
        if (g->names[i].mode == ENDS_LOADED && g->names[i].file == file)
            return (true);
    return (false);
}

void ends_check_rest(void)
{
    const ends_t *g = ends_get();
    const ends_file_t *f = nullptr;

    for (uint32_t i = 0; i < ENDS_NAMES; i++)
        check_name(g, &g->names[i]);
    for (uint32_t i = 0; i < ENDS_FILES; i++) {
        f = &g->files[i];
        if (f->id && !f->given && !keeps_old(g, i)
            && g->names[(f->id - 1) % ENDS_NAMES].mode == ENDS_FREE)
            ends_fail("a module of the content is never loaded");
    }
}

void ends_check_run(void)
{
    const ends_t *g = ends_get();

    for (uint32_t i = 0; i < ENDS_NAMES; i++)
        if (g->names[i].mode != ENDS_FREE)
            ends_fail("a module has no end at the end of the run");
}
