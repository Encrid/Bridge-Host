/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules_config.h"

static void find_in(finding_t *f, uint32_t file)
{
    const cfile_t *at = &f->c->files[file];
    said_t *said = &f->first[f->count];

    if (f->seen[file] && !rules_is_cut("again"))
        return;
    f->seen[file] = true;
    if (f->states(at, f->asked, said)) {
        said->file = file;
        f->count += f->count < CONFIG_FILES;
        if (!rules_is_cut("under"))
            return;
    }
    for (uint32_t i = 0; i < at->named_count; i++)
        find_in(f, at->named[i]);
}

void config_find_first(finding_t *f)
{
    if (f->c->local >= 0)
        find_in(f, (uint32_t)f->c->local);
    if (!f->count)
        find_in(f, 0);
}
