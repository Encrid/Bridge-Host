/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

static void free_files(host_t *h)
{
    for (uint32_t i = 0; h->files && i < h->dp.d.files; i++) {
        free(h->files[i].path);
        free(h->files[i].of);
    }
    free(h->files);
    free(h->found);
}

void host_free(host_t *h)
{
    free_files(h);
    stop_watches(h);
    deploy_free(&h->dp);
}