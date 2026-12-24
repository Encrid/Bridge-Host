/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>
#include "ends_cut.h"

bool content_is_missing(content_t *c, file_t *f)
{
    const uint64_t now = os_get_now();
    const bool first = !f->until;

    if (!f->loaded || ends_is_cut("wait"))
        return (false);
    if (first)
        f->until = now + c->dp->d.gone * 1'000'000ULL;
    if (now >= f->until && !ends_is_cut("endless"))
        return (false);
    if (first || ends_is_cut("each"))
        say("missing: %s: %s, for content.gone\n", f->path,
            f->of->who.identity);
    c->watches[f->at].missing = !ends_is_cut("asleep");
    return (true);
}
