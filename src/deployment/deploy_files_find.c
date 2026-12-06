/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static said_t find_quiet(const deploy_files_t *f, const char *const *names,
    uint32_t depth)
{
    const keyed_t k = { names, depth };
    found_t found = config_find(&f->config, config_states_key, &k);

    if (!found.at.value || !config_say_found(&f->config, &k, &found, ""))
        return ((said_t){});
    return (found.at);
}

const manifest_value_t *deploy_files_find(const deploy_files_t *f,
    const char *const *names, uint32_t depth)
{
    return (find_quiet(f, names, depth).value);
}

char *deploy_files_path(const deploy_files_t *f, const char *const *names,
    uint32_t depth)
{
    said_t said = find_quiet(f, names, depth);

    if (!said.value || said.value->kind != MANIFEST_TEXT)
        return (nullptr);
    return (config_path(&f->config, said.file, said.value->text));
}
