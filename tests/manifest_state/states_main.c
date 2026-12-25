/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rows.h"
#include "states.h"

static const char *const REACH[REACH_COUNT] = { "taken", "refused", "split",
    "twice", "list", "path", "phase" };

static bool is_reached(states_t *g, bool all)
{
    for (uint32_t i = 0; i < REACH_COUNT; i++) {
        printf("reach states: %s %u\n", REACH[i], g->reach[i]);
        if (!g->reach[i] && all)
            printf("seed all: states never reached %s\n", REACH[i]);
        all = all && g->reach[i];
    }
    return (all);
}

static int run(int count, char **words)
{
    states_t *g = states_get();
    const bool values = count > 1 && !strcmp(words[1], "values");
    uint32_t pass = 0;

    memset(g->reach, 0, sizeof(g->reach));
    g->mutant = count > 2;
    for (uint32_t i = 0; count > 1 && i < g->seed_count; i++) {
        states_check_seed(g->seeds[i], values);
        if (g->failed)
            printf("seed %llu: %s fails\n", (unsigned long long)g->seeds[i],
                words[1]);
        pass += !g->failed;
    }
    if (pass < g->seed_count || (!values && !is_reached(g, true)))
        return (1);
    return (printf("rule %s: %u seeds pass\n", words[1], pass) < 0);
}

int main(int argc, char **argv)
{
    states_t *g = states_get();
    FILE *f = argc < 2 ? nullptr : fopen(argv[1], "r");
    unsigned long long seed = 0;

    if (!f)
        return (printf("no seeds file\n") > 0);
    while (g->seed_count < STATES_SEEDS && fscanf(f, "%llu", &seed) == 1)
        g->seeds[g->seed_count++] = seed;
    (void)fclose(f);
    return (rows_run(run));
}
