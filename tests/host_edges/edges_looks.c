/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

static uint32_t count_loads(void)
{
    uint32_t loads = 0;

    for (uint32_t i = 0; i < EDGE_FILES; i++)
        loads += edges_get()->files[i].loads;
    return (loads);
}

static const char *check_look(content_t *c, bool fails, enum deploy_look kind)
{
    edges_t *g = edges_get();
    const uint32_t before = count_loads();
    int did = 0;

    g->fails = fails ? edges_pick(c->dp->path_count) : EDGE_PATHS;
    did = deploy_content_look(c, kind);
    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        if (g->files[i].loads > 1 || g->dropped)
            return ("a module whose file stays is unloaded or loads again");
        if (did >= 0 && (g->files[i].bytes[0] == 'm' && !g->files[i].loaded)
            != g->mutant)
            return ("a module that a look met is never loaded");
    }
    g->reach[did < 0]++;
    g->started = g->started || did >= 0;
    if ((did < 0 && !fails) || (count_loads() > before && did <= 0))
        return ("a look tells other work than it did");
    return (g->late ? "a module loads by the setting of another look"
        : nullptr);
}

static const char *run_looks(content_t *c)
{
    static const enum deploy_look KINDS[] = { DEPLOY_LOOK_NOTICES,
        DEPLOY_LOOK_NOTICES, DEPLOY_LOOK_ALL };
    edge_file_t *e = edges_get()->files;
    const uint32_t files = c->dp->d.files;
    const char *fault = nullptr;

    for (uint32_t i = 0; i < files; i++) {
        e[i] = (edge_file_t){ .bytes = "xaa",
            .at = edges_pick(c->dp->path_count) };
        e[i].name[0] = (char)('0' + i);
    }
    for (uint32_t i = 0; !fault && i < 6 * files; i++) {
        if (!e[i % files].loads && (i < files || !edges_pick(3)))
            edges_change(&e[i % files]);
        if (i % files == files - 1)
            fault = check_look(c, i / files < 5 && edges_pick(2), i < files
                ? DEPLOY_LOOK_FIRST : KINDS[edges_pick(3)]);
    }
    return (fault);
}

static content_t begin(edges_t *g)
{
    static char *paths[EDGE_PATHS] = { "0", "1", "2" };
    content_t c = { .dp = &g->h.dp };

    memset(&g->plan, 0, sizeof(g->plan));
    memset(g->files, 0, sizeof(g->files));
    c.dp->d.files = 1 + edges_pick(EDGE_FILES);
    c.dp->path_count = 1 + edges_pick(EDGE_PATHS);
    c.dp->paths = paths;
    c.bridge.unload = host_unload;
    g->started = false;
    g->late = false;
    g->dropped = false;
    return (c);
}

const char *edges_check_looks(void)
{
    file_t files[EDGE_FILES] = {};
    file_t *found[EDGE_FILES] = {};
    watch_t watches[EDGE_PATHS] = {};
    content_t c = begin(edges_get());
    const char *fault = nullptr;

    c.watches = watches;
    c.files = files;
    c.found = found;
    fault = run_looks(&c);
    for (uint32_t i = 0; i < EDGE_FILES; i++) {
        free(files[i].path);
        free(files[i].of);
    }
    return (fault);
}
