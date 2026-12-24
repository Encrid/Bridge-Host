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

    if (n->mode == ENDS_REFUSED && (!f->there
        || f->has.id != n->id || !f->given))
        ends_fail("a refused module whose file went is not forgotten");
    if (n->mode == ENDS_LOADED && !f->there && !n->asked)
        ends_fail("a loaded module whose file went is not unloaded");
    if (n->mode == ENDS_LOADED && !f->there && n->asked < g->worked)
        ends_fail("a refused unload is not asked again");
}

const ends_name_t *ends_get_holder(uint32_t file)
{
    const ends_t *g = ends_get();

    for (uint32_t i = 0; i < ENDS_NAMES; i++)
        if (g->names[i].mode == ENDS_LOADED && g->names[i].file == file)
            return (&g->names[i]);
    return (nullptr);
}

bool ends_is_held(uint32_t file)
{
    const ends_file_t *f = &ends_get()->files[file];
    const ends_name_t *n = ends_get_holder(file);

    if (!n || !f->has.id || f->given || !n->runs.hot)
        return (false);
    return (f->has.id % ENDS_NAMES == n->runs.id % ENDS_NAMES
        && memcmp(&f->has, &n->runs, sizeof(f->has)));
}

bool ends_is_kept(uint32_t file)
{
    return (ends_is_held(file)
        || (ends_get_holder(file) && !ends_get()->files[file].there));
}

void ends_check_rest(void)
{
    const ends_t *g = ends_get();
    const ends_file_t *f = nullptr;

    for (uint32_t i = 0; i < ENDS_NAMES; i++)
        check_name(g, &g->names[i]);
    for (uint32_t i = 0; i < ENDS_FILES; i++) {
        f = &g->files[i];
        if (ends_is_held(i))
            ends_fail("changed bytes never reach a reload");
        if (f->has.id && !f->given && !ends_get_holder(i)
            && g->names[(f->has.id - 1) % ENDS_NAMES].mode == ENDS_FREE)
            ends_fail("a module of the content is never loaded");
    }
}
