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

static const char *check_look(content_t *c, bool fails)
{
    edges_t *g = edges_get();
    const uint32_t before = count_loads();
    int did = 0;

    g->fails = fails ? edges_pick(c->dp->path_count) : EDGE_PATHS;
    g->reach[fails]++;
    did = look(c, DEPLOY_LOOK_NOTICES);
    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        if (g->files[i].loads > 1)
            return ("a look loads a module 2 times");
        if (!fails && (g->files[i].bytes[0] == 'm' && !g->files[i].loaded)
            != g->mutant)
            return ("a module that a look met is never loaded");
    }
    if ((did < 0) != fails || (count_loads() > before && did <= 0))
        return ("a look tells other work than it did");
    return (nullptr);
}

static const char *run_looks(content_t *c)
{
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
            fault = check_look(c, i / files < 5 && edges_pick(2));
    }
    return (fault);
}

const char *edges_check_looks(void)
{
    edges_t *g = edges_get();
    content_t c = { .dp = &g->h.dp };
    file_t files[EDGE_FILES] = {};
    file_t *found[EDGE_FILES] = {};
    const char *fault = nullptr;

    memset(&g->plan, 0, sizeof(g->plan));
    memset(g->files, 0, sizeof(g->files));
    c.dp->d.files = 1 + edges_pick(EDGE_FILES);
    c.dp->path_count = 1 + edges_pick(EDGE_PATHS);
    c.files = files;
    c.found = found;
    fault = run_looks(&c);
    for (uint32_t i = 0; i < EDGE_FILES; i++) {
        free(files[i].path);
        free(files[i].of);
    }
    return (fault);
}
