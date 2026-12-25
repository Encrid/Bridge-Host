/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "os.h"
#include "rules_config.h"

static void make_name(uint32_t file, char *path)
{
    char name[32];

    snprintf(name, sizeof(name), "p%u.toml", file);
    rules_make_path(path, RULES_PATH, name);
}

static size_t put_preset(char *text, size_t room, uint32_t file)
{
    char path[RULES_PATH];
    const char *own = path;

    make_name(file, path);
    for (const char *at = path; *at; at++)
        own = *at == '/' || *at == '\\' ? at + 1 : own;
    return ((size_t)snprintf(text, room, "\"%s\",\n", own));
}

static bool write_file(const rules_graph_t *g, uint32_t at, char *path)
{
    static char text[RULES_TEXT];
    size_t used = (size_t)snprintf(text, sizeof(text), "presets = [\n");

    for (uint32_t i = 0; i < g->links; i++)
        if (g->from[i] == at)
            used += put_preset(text + used, sizeof(text) - used, g->into[i]);
    used += (size_t)snprintf(text + used, sizeof(text) - used, "]\n");
    if (g->value[at])
        snprintf(text + used, sizeof(text) - used, "k = %u\n", g->value[at]);
    make_name(at, path);
    return (rules_put_file(path, text));
}

bool rules_write_graph(const rules_graph_t *g, char *path)
{
    char local[RULES_PATH + 32];
    bool good = true;

    for (uint32_t i = g->files; good && i > 0; i--)
        good = write_file(g, i - 1, path);
    snprintf(local, sizeof(local), "%s.d", path);
    (void)!os_folder_make(local);
    snprintf(local, sizeof(local), "%s.d/local.toml", path);
    if (g->local)
        return (good && rules_put_file(local, g->local == 2 ? "k = 3\n"
            : "other = 3\n"));
    remove(local);
    return (good);
}
