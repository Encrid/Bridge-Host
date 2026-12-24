/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "ends.h"

static bool is_of(const bridge_artifact_t *a, const ends_bytes_t *b)
{
    return (a->len == b->len && !memcmp(a->bytes, b->bytes, a->len));
}

static void take_bytes(const bridge_artifact_t *a, bool refuses)
{
    ends_t *g = ends_get();
    ends_name_t *n = ends_name_of(a->cfg.identity);
    ends_file_t *f = &g->files[n->file];
    const bool now = is_of(a, &f->has);

    if (!now && !is_of(a, &f->held))
        ends_fail("a reload gets bytes that its file never had");
    f->given = f->given || now;
    f->gave = f->gave || is_of(a, &f->saw);
    g->reach[REACH_BACK] += n->asked && is_of(a, &f->held);
    if (refuses)
        return;
    n->runs = now ? f->has : f->held;
    n->id = n->runs.id;
}

int ends_reload(void *, const bridge_artifact_t *a, uint32_t count)
{
    bool refuses = ends_refuses();

    for (uint32_t i = 0; i < count; i++)
        if (ends_name_of(a[i].cfg.identity)->mode != ENDS_LOADED) {
            ends_fail("a reload names a module that is not loaded");
            refuses = true;
        }
    for (uint32_t i = 0; i < count; i++)
        take_bytes(&a[i], refuses);
    return (refuses);
}
