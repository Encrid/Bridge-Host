/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

void host_free(host_t *h)
{
    if (h->ct.dp)
        content_free(&h->ct);
    deploy_free(&h->dp);
}