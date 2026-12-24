/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends_cut.h"
#include "ends.h"

bool ends_is_cut(const char *name)
{
    return (!strcmp(ends_get()->cut, name));
}

bool content_has_name(const file_t *f, const char *who)
{
    return (f->of && ((f->loaded && ends_is_cut("module"))
        || !strncmp(f->of->who.identity, who, strcspn(who, "@") + 1)));
}

static bool is_kept(const file_t *f)
{
    const uint32_t file = ends_name_of(f->of->who.identity)->file;

    if (ends_get()->ending)
        return (ends_is_cut("run"));
    return (ends_is_cut(ends_get()->files[file].there ? "changed" : "gone"));
}

void content_forget(content_t *c, file_t *f)
{
    if (f->refused && !is_kept(f))
        c->bridge.forget(c->bridge.ud, f->of->who.identity);
    f->refused = false;
}

void content_forget_name(content_t *c, const char *who)
{
    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        if (!content_has_name(&c->files[i], who) || !c->files[i].refused)
            continue;
        if (!ends_is_cut("other"))
            c->bridge.forget(c->bridge.ud, c->files[i].of->who.identity);
        c->files[i].refused = false;
    }
}
