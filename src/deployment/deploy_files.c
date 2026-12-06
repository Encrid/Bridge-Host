/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

deploy_files_t *deploy_files_open(const char *path)
{
    deploy_files_t *f = host_calloc(1, sizeof(*f));

    if (f && config_read(&f->config, path))
        return (f);
    deploy_files_close(f);
    return (nullptr);
}

const manifest_value_t *deploy_files_find(const deploy_files_t *f,
    const char *const *names, uint32_t depth)
{
    return (config_find_key(&f->config, names, depth).value);
}

char *deploy_files_path(const deploy_files_t *f, const char *const *names,
    uint32_t depth)
{
    said_t said = config_find_key(&f->config, names, depth);

    if (!said.value || said.value->kind != MANIFEST_TEXT)
        return (nullptr);
    return (config_path(&f->config, said.file, said.value->text));
}

manifest_names_t deploy_files_names(const deploy_files_t *f,
    const char *const *names, uint32_t depth)
{
    const keyed_t under = { names, depth };

    return (config_names(&f->config, &under));
}

void deploy_files_close(deploy_files_t *f)
{
    if (!f)
        return;
    config_free(&f->config);
    free(f);
}
