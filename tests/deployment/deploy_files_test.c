/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "deploy_test.h"

static void show_value(const manifest_value_t *v)
{
    if (!v) {
        printf("value none\n");
        return;
    }
    if (v->kind == MANIFEST_TEXT)
        printf("value %s\n", v->text);
    else if (v->kind == MANIFEST_WHOLE)
        printf("value %lld\n", (long long)v->whole);
    else
        printf("value of kind %u\n", v->kind);
}

static void show_path(const deploy_files_t *f, const char *const *names,
    uint32_t depth, const char *file)
{
    char *path = deploy_files_path(f, names, depth);
    const char *slash = strrchr(file, '/');
    size_t folder = slash ? (size_t)(slash - file) + 1 : 0;

    if (!path)
        printf("path none\n");
    else if (!strncmp(path, file, folder))
        printf("path in the folder of the file: %s\n", path + folder);
    else
        printf("path elsewhere: %s\n", path);
    free(path);
}

static void show_names(const deploy_files_t *f, const char *const *names,
    uint32_t depth)
{
    manifest_names_t got = deploy_files_names(f, names, depth);

    printf("names");
    for (uint32_t i = 0; i < got.count; i++)
        printf(" %s", got.names[i]);
    printf("\n");
    free(got.names);
}

int run_files(int count, char **words)
{
    deploy_files_t *f = deploy_files_open(words[2]);
    const char *const *names = (const char *const *)&words[3];
    uint32_t depth = (uint32_t)(count - 3);

    if (!f)
        return (1);
    show_value(deploy_files_find(f, names, depth));
    show_path(f, names, depth, words[2]);
    show_names(f, names, depth);
    deploy_files_close(f);
    return (0);
}
