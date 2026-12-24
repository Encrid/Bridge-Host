/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

void content_give(content_t *c, file_t *f, const bridge_artifact_t *a)
{
    const char *who = f->of->who.identity;

    content_forget_name(c, who);
    f->refused = c->bridge.load(c->bridge.ud, a) != 0;
    f->loaded = !f->refused;
    c->worked += f->loaded;
    if (f->refused)
        say("not loaded: %s: %s was refused\n", f->path, who);
    else
        say("loaded: %s, %s, %s\n", who, a->backend, f->path);
}

void content_wake(content_t *c, const char *who)
{
    file_t *f = c->files;

    for (uint32_t i = 0; i < c->dp->d.files; i++, f++) {
        if (!f->left || !content_has_name(f, who))
            continue;
        f->left = false;
        f->found = true;
    }
}
