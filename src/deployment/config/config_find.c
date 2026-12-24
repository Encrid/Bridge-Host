/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "config.h"
#include "say.h"

found_t config_find(const config_t *c, states_fn *states, const void *asked)
{
    finding_t f = { .c = c, .states = states, .asked = asked };

    config_find_first(&f);
    for (uint32_t i = 1; i < f.count; i++)
        if (!toml_is_same(f.first[0].value, f.first[i].value))
            return ((found_t){ f.first[0], f.first[i] });
    return ((found_t){ .at = f.first[0] });
}

said_t config_find_key(const config_t *c, const char *const *names,
    uint32_t depth)
{
    const keyed_t k = { names, depth };
    found_t f = config_find(c, config_states_key, &k);

    if (!config_say_found(c, &k, &f, ""))
        return ((said_t){});
    return (f.at);
}

void config_say_value(const config_t *c, const keyed_t *key,
    const found_t *f, const shown_t *how)
{
    if (!f->at.value)
        return;
    say_part("%s", how->prefix);
    config_say_key(key->names, key->depth);
    say_part(" = ");
    toml_say(f->at.value);
    config_say_where(c, &f->at);
    if (how->states && f->at.file != UINT32_MAX)
        config_say_over(c, how->states, how->asked, &f->at);
    say("\n");
}
