/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "config.h"
#include "say.h"

int32_t config_add_named(config_t *c, char *path, int32_t by, uint32_t line)
{
    if (c->count < CONFIG_FILES)
        return (config_add_file(c, path, by, line));
    say("refused: %s:%u: presets: more than %u files\n", c->files[by].path,
        line, CONFIG_FILES);
    free(path);
    return (-1);
}
