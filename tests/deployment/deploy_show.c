/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "deploy_test.h"

static const char *get_leaf(const char *path)
{
    const char *slash = strrchr(path, '/');
    const char *back = strrchr(path, '\\');

    if (back && (!slash || back > slash))
        slash = back;
    return (slash ? slash + 1 : path);
}

static void show_world(const deploy_view_t *v)
{
    const bridge_config_t *w = v->world;

    printf("phases");
    for (uint32_t i = 0; i < w->phase_count; i++)
        printf(" %s/%u", w->phases[i], v->again[i]);
    printf("\nthreads %u order %u unloads %u\n", w->threads, w->order_count,
        v->unload_count);
    printf("failure_gap %d\n", w->failure_gap);
    printf("files %u depth %u rounds %u paths %u ignore %u\n", v->files,
        v->depth, v->rounds, v->path_count, v->ignore_count);
    printf("records %u %u live %u usage %u\n", v->written, v->failing,
        v->live, v->usage);
}

void show_view(const deploy_t *d)
{
    const deploy_view_t *v = deploy_get(d);
    const bridge_backend_t *b = nullptr;

    show_world(v);
    for (uint32_t i = 0; i < v->world->backend_count; i++) {
        b = &v->world->backends[i];
        printf("backend %s %s settings %u\n", b->name, get_leaf(b->library),
            b->setting_count);
    }
}
