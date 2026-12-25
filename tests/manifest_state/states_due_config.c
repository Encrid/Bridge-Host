/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static uint32_t add_name(const char **names, uint32_t count, const char *one)
{
    for (uint32_t i = 0; i < count; i++)
        if (!strcmp(names[i], one))
            return (count);
    names[count] = one;
    return (count + 1);
}

bool states_due_names(uint32_t at)
{
    states_t *g = states_get();
    const states_key_t *k = states_key(at);
    const states_found_t f = states_due_find(k->name, k->check);
    const char *names[3] = {};
    uint32_t count = 0;

    if (!f.value)
        return (false);
    for (uint32_t i = 0; i < f.value->count; i++)
        count = add_name(names, count, f.value->items[i].text);
    states_put_names(&g->config, names, f.value->kind == MANIFEST_LIST
        ? count : k->none);
    return (true);
}

bool states_due_phases(void)
{
    states_t *g = states_get();
    const states_entry_t *e = &g->entries[STATES_ENTRIES - STATES_PHASES];
    bool all = g->undeclared != 3;

    for (uint32_t i = 0; g->undeclared != 3 && i < g->phase_count; i++, e++) {
        if (!e->host)
            states_due_told(MANIFEST_TOLD_NOT_STATED, e->name, nullptr,
                nullptr);
        if (e->host == 1)
            states_put(&g->config, "phase %s '%s'\n", e->name + 7,
                e->stated.text);
        all = all && e->host == 1;
        g->reach[REACH_PHASE]++;
    }
    return (all);
}
