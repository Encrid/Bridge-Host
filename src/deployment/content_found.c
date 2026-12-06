/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static const char *get_identity(const void *ud, uint32_t at)
{
    const content_t *c = ud;

    return (c->files[at].of ? c->files[at].of->who.identity : nullptr);
}

uint32_t content_unfound(const content_t *c)
{
    const deploy_found_t found = { c, c->dp->d.files, get_identity };

    return (config_unfound(c->dp, &found));
}