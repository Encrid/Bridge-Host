/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

bool content_has_name(const file_t *f, const char *who)
{
    return (f->of && !strncmp(f->of->who.identity, who,
        strcspn(who, "@") + 1));
}

void content_forget(content_t *c, file_t *f)
{
    if (f->refused && c->bridge.forget)
        c->bridge.forget(c->bridge.ud, f->of->who.identity);
    f->refused = false;
}

void content_forget_name(content_t *c, const char *who)
{
    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (content_has_name(&c->files[i], who))
            content_forget(c, &c->files[i]);
}

bool content_unload(content_t *c, file_t *f)
{
    const char *who = f->of->who.identity;

    f->gone = c->bridge.unload(c->bridge.ud, who) != 0;
    f->asked = c->worked;
    if (f->gone)
        return (false);
    say("unloaded: %s: %s is gone\n", who, f->path);
    c->worked++;
    content_wake(c, who);
    return (true);
}

int content_unload_gone(content_t *c, int did)
{
    file_t *f = nullptr;
    uint32_t at = 0;

    while (at < c->dp->d.files) {
        f = &c->files[at++];
        if (!f->gone || c->watches[f->at].shut || f->asked == c->worked)
            continue;
        if (!content_drop(c, f))
            continue;
        did++;
        at = 0;
    }
    return (did);
}
