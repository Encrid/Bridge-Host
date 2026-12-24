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

bool content_drop(content_t *c, file_t *f)
{
    const bool loaded = f->loaded;

    if (loaded && !content_unload(c, f)) {
        content_undo(f);
        return (false);
    }
    content_forget(c, f);
    free(f->next);
    free(f->path);
    free(f->of);
    *f = (file_t){};
    return (loaded);
}

void drop_gone(content_t *c, look_t *lk, uint32_t at)
{
    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (!c->files[i].gone && content_is_gone(&c->files[i], at))
            lk->did += content_is_missing(c, &c->files[i])
                || content_drop(c, &c->files[i]);
}
