/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "states.h"

static uint32_t give_phases(void *ud, const char ***names)
{
    states_t *g = ud;
    const uint32_t count = g->phase_count;

    if (g->undeclared == 3)
        return (MANIFEST_NO_MEMORY);
    *names = calloc(count + 1, sizeof(**names));
    if (!*names)
        exit(3);
    for (uint32_t i = 0; i < count; i++)
        (*names)[i] = g->entries[STATES_ENTRIES - STATES_PHASES + i].name + 7;
    return (count);
}

static uint32_t count_undeclared(void *ud, const char *const *names,
    uint32_t count)
{
    states_t *g = ud;

    states_put_names(&g->got, names, count);
    return (g->undeclared == 2 ? MANIFEST_NO_MEMORY : g->undeclared % 3);
}

static void take_told(void *ud, const manifest_told_t *told)
{
    states_t *g = ud;

    states_put_told(&g->got, told);
}

manifest_host_t states_host(void)
{
    return ((manifest_host_t){ states_get(), states_parse, states_find,
        give_phases, count_undeclared, take_told });
}
