/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

bool content_init(content_t *c, deploy_t *dp)
{
    *c = (content_t){ .dp = dp };
    c->files = host_calloc(dp->d.files, sizeof(*c->files));
    c->found = host_calloc(dp->d.files, sizeof(*c->found));
    c->watches = host_calloc(dp->path_count, sizeof(*c->watches));
    return (c->files && c->found && c->watches);
}

void content_free(content_t *c)
{
    for (uint32_t i = 0; c->files && i < c->dp->d.files; i++) {
        free(c->files[i].path);
        free(c->files[i].of);
        free(c->files[i].next);
    }
    free(c->files);
    free(c->found);
    stop_watches(c);
}
