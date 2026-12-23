/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_world.h"

static uint32_t find(world_rules_t *w, const char *name)
{
    uint32_t i = 0;

    while (i < w->reach_count && strcmp(w->reach_names[i], name))
        i++;
    if (i == w->reach_count && i < REACH_MOST) {
        w->reach_names[i] = name;
        w->reach[i] = 0;
        w->reach_count++;
    }
    return (i);
}

void world_reach(world_rules_t *w, const char *name)
{
    uint32_t i = find(w, name);

    if (i < w->reach_count)
        w->reach[i]++;
}

void world_reach_expect(world_rules_t *w, const char *const *names,
    uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
        (void)find(w, names[i]);
}

void world_reach_refusals(world_rules_t *w)
{
    for (uint32_t i = 0; i < w->refusal_count; i++)
        (void)find(w, w->refusals[i].error);
}

int world_reach_check(const world_rules_t *w, const char *rule)
{
    int missed = 0;

    for (uint32_t i = 0; i < w->reach_count; i++)
        printf("reach %s: %s %u\n", rule, w->reach_names[i], w->reach[i]);
    for (uint32_t i = 0; i < w->reach_count; i++) {
        if (w->reach[i] == 0)
            printf("seed all: %s never reached %s\n", rule,
                w->reach_names[i]);
        missed += w->reach[i] == 0;
    }
    return (missed != 0);
}
