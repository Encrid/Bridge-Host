/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

static const char *get_identity(const void *ud, uint32_t at)
{
    const host_t *h = ud;

    return (h->files[at].of ? h->files[at].of->who.identity : nullptr);
}

uint32_t host_unfound(const host_t *h)
{
    const deploy_found_t found = { h, h->dp.d.files, get_identity };

    return (config_unfound(&h->dp, &found));
}