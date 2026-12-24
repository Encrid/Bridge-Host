/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

bool meet(content_t *, file_t *f, const char *path, handed_t *now)
{
    if (f->loaded) {
        free(now);
        return (false);
    }
    free(f->of);
    f->of = now;
    now->who.identity = now->bytes + 1;
    return (keep_path(f, path) && now->bytes[0] == 'm');
}

void load_found(content_t *, file_t *f, bool)
{
    edges_t *g = edges_get();
    edge_file_t *e = &g->files[f->path[0] - '0'];

    f->loaded = true;
    e->loads++;
    e->loaded = f->of->bytes[2] == e->bytes[2];
}

int reload_held(content_t *)
{
    const edge_plan_t *p = &edges_get()->plan;

    return (p->ran && p->again[p->ran - 1]);
}

void retry_unread(content_t *, seeing_t *)
{
}

char *os_folder_read_file(os_folder_t *, const char *name, size_t *len)
{
    edge_file_t *e = &edges_get()->files[name[0] - '0'];

    *len = strlen(e->bytes);
    return (e->bytes);
}
