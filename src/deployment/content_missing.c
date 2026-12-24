/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"
#include "os.h"

bool content_is_missing(content_t *c, file_t *f)
{
    const uint64_t now = os_get_now();
    const bool first = !f->until;

    if (!f->loaded)
        return (false);
    if (first)
        f->until = now + c->dp->d.gone * 1'000'000ULL;
    if (now >= f->until)
        return (false);
    if (first)
        say("missing: %s: %s, for content.gone\n", f->path,
            f->of->who.identity);
    c->watches[f->at].missing = true;
    return (true);
}
