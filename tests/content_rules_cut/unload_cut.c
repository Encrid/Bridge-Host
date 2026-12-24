/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends_cut.h"

bool content_unload(content_t *c, file_t *f)
{
    const char *who = f->of->who.identity;

    f->gone = c->bridge.unload(c->bridge.ud, who) != 0;
    f->asked = c->worked;
    if (f->gone)
        return (ends_is_cut("drop"));
    c->worked++;
    if (!ends_is_cut("wake"))
        content_wake(c, who);
    return (true);
}

int content_unload_gone(content_t *c, int did)
{
    file_t *f = nullptr;
    uint32_t at = ends_is_cut("again") ? c->dp->d.files : 0;

    while (at < c->dp->d.files) {
        f = &c->files[at++];
        if (!f->gone || c->watches[f->at].shut
            || (f->asked == c->worked && !ends_is_cut("often")))
            continue;
        if (!content_drop(c, f))
            continue;
        did++;
        at = 0;
    }
    return (did);
}
