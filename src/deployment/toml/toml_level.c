/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "toml.h"

bool toml_go_in(reading_t *r)
{
    static_assert(TOML_LEVELS == 32);
    if (r->levels == TOML_LEVELS)
        return (toml_refuse(r, "a value with more than 32 levels"));
    r->levels++;
    return (true);
}

bool toml_go_out(reading_t *r)
{
    r->levels--;
    return (true);
}

bool toml_is_full(const reading_t *r)
{
    return (r->into->count >= r->most);
}
