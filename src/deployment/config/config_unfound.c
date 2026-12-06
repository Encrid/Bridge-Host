/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool is_found(const deploy_found_t *found, const char *identity)
{
    const char *one = nullptr;

    for (uint32_t i = 0; i < found->count; i++) {
        one = found->identity(found->ud, i);
        if (one && !strcmp(one, identity))
            return (true);
    }
    return (false);
}

static const char *get_named(const entry_t *e)
{
    if (e->depth >= 2 && !strcmp(e->key[0], "module")
        && strchr(e->key[1], '@'))
        return (e->key[1]);
    if (e->depth == 3 && !strcmp(e->key[0], "content")
        && !strcmp(e->key[1], "load") && strchr(e->key[2], '@'))
        return (e->key[2]);
    return (nullptr);
}

static bool say_unfound(const deploy_found_t *found, const cfile_t *f,
    const entry_t *e, manifest_names_t *said)
{
    const char *named = get_named(e);
    uint32_t count = said->count;

    if (!named || is_found(found, named))
        return (false);
    manifest_add_name(said, named);
    if (said->count == count && !said->lost)
        return (false);
    say("refused: %s:%u: %s: no module found is it\n", f->path, e->line,
        named);
    return (true);
}

static void say_found_ones(const deploy_found_t *found)
{
    const char *one = nullptr;

    say_part("found:");
    for (uint32_t i = 0; i < found->count; i++) {
        one = found->identity(found->ud, i);
        if (one && one[0])
            say_part(" %s", one);
    }
    say("\n");
}

uint32_t config_unfound(const deploy_t *dp, const deploy_found_t *found)
{
    manifest_names_t said = {};
    uint32_t refused = 0;
    const cfile_t *f = nullptr;

    for (uint32_t i = 0; i < dp->config.count; i++) {
        f = &dp->config.files[i];
        for (uint32_t j = 0; j < f->toml.count; j++)
            refused += say_unfound(found, f, &f->toml.entries[j], &said);
    }
    free(said.names);
    if (refused)
        say_found_ones(found);
    return (refused);
}
