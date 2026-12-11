/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "config.h"

static bool is_owner(const char *name)
{
    const char *colon = strchr(name, ':');

    if (!strcmp(name, "host"))
        return (true);
    return (colon && colon != name && colon[1] && !strchr(colon + 1, ':')
        && !strchr(name, '@'));
}

const char *config_check_ranges(const entry_t *e, bool local)
{
    bool part = e->depth == 3 && (!strcmp(e->key[2], "first")
        || !strcmp(e->key[2], "count"));

    if (local)
        return ("fixed when the world is made: not in the local file");
    if (e->depth == 1 && e->value.kind != MANIFEST_TABLE)
        return ("{} or a table of modules and their ranges");
    if (e->depth == 1)
        return (nullptr);
    if (!is_owner(e->key[1]))
        return ("host, or the identity of a module with no version");
    if (part)
        return (config_check_value(&e->value, CHECK_COUNT));
    return ("first or count, of a range");
}
