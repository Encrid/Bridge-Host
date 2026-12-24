/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

file_t *find_file(content_t *c, const char *path)
{
    file_t *free_one = nullptr;

    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        if (c->files[i].path && !strcmp(c->files[i].path, path))
            return (&c->files[i]);
        if (!c->files[i].path && !free_one)
            free_one = &c->files[i];
    }
    return (free_one);
}

bool keep_path(file_t *f, const char *path)
{
    if (!f->path)
        f->path = host_malloc(strlen(path) + 1);
    if (f->path)
        strcpy(f->path, path);
    return (f->path != nullptr);
}

void drop_gone(content_t *c, look_t *lk, uint32_t at)
{
    file_t *f = nullptr;

    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        f = &c->files[i];
        if (!content_is_gone(f, at))
            continue;
        if (f->loaded && !c->bridge.unload(c->bridge.ud,
            f->of->who.identity))
            say("unloaded: %s: %s is gone\n", f->of->who.identity,
                f->path);
        lk->did += f->loaded;
        free(f->path);
        free(f->of);
        free(f->next);
        *f = (file_t){};
    }
}
