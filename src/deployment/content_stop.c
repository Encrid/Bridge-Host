/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool is_named(const char *identity, const char *name)
{
    size_t len = strlen(name);

    return (!strncmp(identity, name, len) && identity[len] == '@');
}

static bool is_loaded(const content_t *c, const char *name)
{
    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (c->files[i].loaded && is_named(c->files[i].of->who.identity, name))
            return (true);
    return (false);
}

static bool waits(const content_t *c, const char *identity)
{
    const pairs_t *p = &c->dp->orders[ORDER_UNLOADS];

    for (uint32_t i = 0; i < p->count; i++)
        if (is_named(identity, p->pairs[i].after)
            && is_loaded(c, p->pairs[i].before))
            return (true);
    return (false);
}

static file_t *pick_next(content_t *c)
{
    file_t *next = nullptr;
    file_t *f = nullptr;

    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        f = &c->files[i];
        if (f->loaded && !waits(c, f->of->who.identity) && (!next
            || strcmp(f->of->who.identity, next->of->who.identity) < 0))
            next = f;
    }
    return (next);
}

void content_unload_all(content_t *c)
{
    file_t *f = pick_next(c);
    [[maybe_unused]] int unloaded = 0;

    while (f) {
        unloaded = c->bridge.unload(c->bridge.ud, f->of->who.identity);
        f->loaded = false;
        f = pick_next(c);
    }
    for (uint32_t i = 0; i < c->dp->d.files; i++)
        content_forget(c, &c->files[i]);
}
