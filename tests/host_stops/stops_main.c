/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rows.h"
#include "stops_rules.h"

static bool read_seeds(const char *path)
{
    stops_t *g = stops_get();
    FILE *f = fopen(path, "r");
    unsigned long long s = 0;

    if (!f)
        return (false);
    while (g->seed_count < STOPS_SEEDS && fscanf(f, "%llu", &s) == 1)
        g->seeds[g->seed_count++] = s ? s : 1;
    (void)fclose(f);
    return (g->seed_count > 0);
}

static bool claim_reach(void)
{
    static const char *const REACH[STOPS_REACH] = { "stops-itself",
        "stops-another", "same-identity", "refused", "repaired",
        "group", "plain-name", "accent", "japanese", "emoji",
        "quote", "drive" };
    stops_t *g = stops_get();
    bool all = true;

    for (uint32_t i = 0; i < STOPS_REACH; i++) {
        printf("reach stops: %s %u\n", REACH[i], g->reach[i]);
        if (!g->reach[i])
            printf("seed all: stops never reached %s\n", REACH[i]);
        all = all && g->reach[i];
        g->reach[i] = 0;
    }
    return (all);
}

static bool check_seed(uint64_t seed)
{
    stops_t *g = stops_get();
    const char *fault = nullptr;

    g->x = seed;
    g->stopper = STOPS_NONE;
    g->fault = nullptr;
    for (uint32_t i = 0; i < STOPS_NAMES; i++)
        g->has[i] = STOPS_NONE;
    fault = stops_check();
    if (fault)
        printf("seed %llu: %s\n", (unsigned long long)seed, fault);
    return (!fault);
}

static int run_row(int count, char **words)
{
    stops_t *g = stops_get();
    uint32_t pass = 0;

    g->mutant = count == 3 && !strcmp(words[2], "deaf");
    g->cut = count == 4 ? words[3] : "";
    if (count < 2 || strcmp(words[1], "stops"))
        return (printf("no such rule\n"), 2);
    for (uint32_t i = 0; i < g->seed_count; i++)
        pass += check_seed(g->seeds[i]);
    if (!claim_reach() || pass != g->seed_count)
        return (1);
    printf("rule stops: %u seeds pass\n", pass);
    return (0);
}

int main(int argc, char **argv)
{
    int status = 0;

    stops_get()->args = argv;
    if (argc != 7 || !read_seeds(argv[1]) || !stops_read_modules())
        return (printf("give a file of seeds, the presets, the backend and "
            "the modules, the host and its cut\n"), 2);
    status = rows_run(run_row);
    stops_drop_modules();
    return (status);
}
