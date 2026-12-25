/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

static bool edges_drives(void)
{
#ifdef _WIN32
    return (true);
#else
    return (false);
#endif
}

static size_t draw_path(char *path)
{
    static const char SLASHES[] = { '/', '\\' };
    const uint32_t folders = edges_pick(4);
    size_t len = 0;

    if (edges_pick(2)) {
        path[len++] = (char)('A' + edges_pick(26));
        path[len++] = ':';
        if (!edges_drives() || edges_pick(4))
            path[len++] = SLASHES[edges_pick(2)];
    } else if (edges_pick(2)) {
        path[len++] = SLASHES[edges_pick(2)];
    }
    for (uint32_t i = 0; i < folders; i++) {
        path[len++] = (char)('a' + edges_pick(26));
        path[len++] = SLASHES[edges_pick(2)];
    }
    memcpy(path + len, "x.toml", 7);
    return (len);
}

static bool is_whole(char *path, size_t folder)
{
    char whole[EDGE_TEXT + 64] = "";

    snprintf(whole, sizeof(whole), "%s%s", edges_get()->entered, "x.toml");
    if (folder && path[folder - 1] != ':')
        path[folder - 1] = '/';
    return (!strcmp(whole, path));
}

static bool is_told(const char *given, const char *path, size_t folder)
{
    const size_t len = folder - (path[folder - 1] != ':');

    return (strlen(given) == len && !memcmp(given, path, len));
}

const char *edges_check_beside(void)
{
    edges_t *g = edges_get();
    char path[64] = "";
    char given[64] = "";
    const size_t folder = draw_path(path);
    const char *name = nullptr;

    g->entered[0] = 0;
    g->refuses = folder && !edges_pick(4);
    g->reach[g->refuses]++;
    memcpy(given, path, sizeof(path));
    name = config_go_beside(given);
    if (g->refuses != !name)
        return ("a refused folder gives a name");
    if (!name && !is_told(given, path, folder))
        return ("a refused folder is told by another name");
    if (name && strcmp(name, "x.toml"))
        return ("a path gives another name than its file");
    if (is_whole(path, folder) == g->mutant)
        return ("the folder and the name are not the path");
    return (nullptr);
}
