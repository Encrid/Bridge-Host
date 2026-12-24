/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_config.h"

static const char **get_cut(void)
{
    static const char *cut = "";

    return (&cut);
}

void rules_set_cut(const char *name)
{
    *get_cut() = name;
}

bool rules_is_cut(const char *name)
{
    return (!strcmp(*get_cut(), name));
}
