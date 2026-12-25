/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_config.h"

static bool states(const cfile_t *f, const void *asked, said_t *said)
{
    static const value_t STOP = { .kind = MANIFEST_WHOLE };
    const rules_asked_t *a = asked;

    if (!a->looks[f - a->c->files]++)
        return (config_states_key(f, &a->key, said));
    *said = (said_t){ .value = &STOP };
    return (true);
}

static bool is_first(const rules_graph_t *g, const config_t *c,
    const said_t *at)
{
    const char *name = strrchr(c->files[at->file].path, '_');
    uint32_t file = 0;

    if (g->local == 2)
        return ((int32_t)at->file == c->local && at->value->whole == 3);
    return (name && sscanf(name, "_p%u.toml", &file) == 1
        && file < g->files && g->first[file]
        && g->value[file] == at->value->whole);
}

const char *rules_check_find(const rules_graph_t *g, const config_t *c)
{
    static const char *const K[] = { "k" };
    uint32_t looks[RULES_FILES + 1] = {};
    const rules_asked_t asked = { { K, 1 }, c, looks };
    const found_t f = config_find(c, states, &asked);
    bool has[3] = { [1] = g->local == 2 };

    for (uint32_t i = 0; i < g->files; i++)
        has[g->first[i] ? g->value[i] : 0] = true;
    for (uint32_t i = 0; i < c->count; i++)
        if (looks[i] > 1)
            return ("a search reads a file more than 1 time");
    if ((has[1] || has[2]) != (f.at.value != nullptr))
        return ("a key has a value against its files, or has none");
    if ((has[1] && has[2]) != (f.other.value != nullptr))
        return ("2 values clash against their files, or do not");
    if ((f.at.value && !is_first(g, c, &f.at))
        || (f.other.value && !is_first(g, c, &f.other)))
        return ("a value is of a file that is not over the others");
    return (nullptr);
}
