/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"
#include "rows.h"

static bool read_seeds(const char *path)
{
    ends_t *g = ends_get();
    FILE *f = fopen(path, "r");
    unsigned long long s = 0;

    if (!f)
        return (false);
    while (g->seed_count < ENDS_SEEDS && fscanf(f, "%llu", &s) == 1)
        g->seeds[g->seed_count++] = s ? s : 1;
    (void)fclose(f);
    return (g->seed_count > 0);
}

static bool claim_reach(void)
{
    static const char *const REACH[ENDS_REACH] = { "gone", "changed",
        "other-file", "end-of-run", "asked-again", "stopped", "back",
        "same-again", "changed-again", "2-missing", "exact-time", "locked",
        "shut", "folder-back", "folder-below", "gone-in-the-walk" };
    ends_t *g = ends_get();
    bool all = true;

    for (uint32_t i = 0; i < ENDS_REACH; i++) {
        printf("reach ends: %s %u\n", REACH[i], g->reach[i]);
        if (!g->reach[i])
            printf("seed all: ends never reached %s\n", REACH[i]);
        all = all && g->reach[i];
        g->reach[i] = 0;
    }
    return (all);
}

static bool check_seed(uint64_t seed)
{
    ends_t *g = ends_get();
    const char *fault = nullptr;

    g->x = seed;
    g->now = 0;
    g->worked = 0;
    g->clock = 0;
    g->settle = 5 * ends_pick(2);
    g->gone = 7 * !!ends_pick(4);
    memset(g->files, 0, sizeof(g->files));
    memset(g->names, 0, sizeof(g->names));
    g->last = ENDS_NONE;
    g->waits = ENDS_NONE;
    g->stops = false;
    g->ending = false;
    g->fault = nullptr;
    fault = ends_check();
    if (fault)
        printf("seed %llu: %s\n", (unsigned long long)seed, fault);
    return (!fault);
}

static int run_row(int count, char **words)
{
    ends_t *g = ends_get();
    uint32_t pass = 0;

    g->mutant = count == 3 && !strcmp(words[2], "deaf");
    g->cut = count == 4 ? words[3] : "";
    if (count < 2 || strcmp(words[1], "ends"))
        return (printf("no such rule\n"), 2);
    for (uint32_t i = 0; i < g->seed_count; i++)
        pass += check_seed(g->seeds[i]);
    if (!claim_reach() || pass != g->seed_count)
        return (1);
    printf("rule ends: %u seeds pass\n", pass);
    return (0);
}

int main(int argc, char **argv)
{
    if (argc != 3 || !read_seeds(argv[1]))
        return (printf("give a file of seeds and the presets\n"), 2);
    ends_get()->scratch = argv[1];
    ends_get()->presets = argv[2];
    return (rows_run(run_row));
}
