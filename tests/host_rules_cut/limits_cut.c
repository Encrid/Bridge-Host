/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "rules_config.h"
#include "say.h"

bool toml_go_in(reading_t *r)
{
    if (r->levels == (rules_is_cut("levels") ? 2 : 1) * TOML_LEVELS)
        return (toml_refuse(r, "a value with more than 32 levels"));
    r->levels++;
    return (true);
}

bool toml_go_out(reading_t *r)
{
    r->levels -= !rules_is_cut("out");
    return (true);
}

bool toml_is_full(const reading_t *r)
{
    return (r->into->count >= r->most && !rules_is_cut("statements"));
}

int32_t config_add_named(config_t *c, char *path, int32_t by, uint32_t line)
{
    if (c->count < CONFIG_FILES || rules_is_cut("files"))
        return (config_add_file(c, path, by, line));
    say("refused: %s:%u: presets: more than %u files\n", c->files[by].path,
        line, CONFIG_FILES);
    free(path);
    return (-1);
}
