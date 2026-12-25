/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static int order_files(const void *left, const void *right)
{
    const file_t *l = *(file_t *const *)left;
    const file_t *r = *(file_t *const *)right;
    int order = strcmp(l->of->who.identity, r->of->who.identity);

    return (order ? order : strcmp(l->path, r->path));
}

int content_take_found(content_t *c)
{
    int count = 0;

    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        if (c->files[i].found)
            c->found[count++] = &c->files[i];
        c->files[i].found = false;
    }
    qsort(c->found, (size_t)count, sizeof(c->found[0]), order_files);
    return (count);
}
