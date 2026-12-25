/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "many.h"
#include "rows.h"

static bool check_seed(uint64_t seed)
{
    many_t *g = many_get();
    const char *why = nullptr;

    g->x = seed * 0x9E37'79B9'7F4A'7C15 | 1;
    for (uint32_t i = 0; !why && i < 8; i++) {
        g->lists = i % 2;
        g->most = i < 2 ? MANY_WORDS : 512U << many_pick(4);
        many_draw();
        why = many_check();
    }
    if (why)
        printf("seed %llu: %s\n", (unsigned long long)seed, why);
    return (!why);
}

static bool claim_reach(void)
{
    static const char *const REACH[MANY_REACH] = {
        "more-than-1000-settings", "more-than-1000-names", "name-again",
        "stated-twice", "less-than-16-settings", "name-with-equals",
        "block-refused" };
    const many_t *g = many_get();
    bool all = true;

    for (uint32_t i = 0; i < MANY_REACH; i++) {
        printf("reach many: %s %u\n", REACH[i], g->reach[i]);
        if (!g->reach[i])
            printf("seed all: many never reached %s\n", REACH[i]);
        all = all && g->reach[i];
    }
    return (all);
}

static int run(int count, char **)
{
    many_t *g = many_get();
    FILE *f = fopen(g->seeds, "r");
    unsigned long long seed = 0;
    uint32_t pass = 0;
    uint32_t seeds = 0;

    memset(g->reach, 0, sizeof(g->reach));
    g->mutant = count > 2;
    for (; f && fscanf(f, "%llu", &seed) == 1; seeds++)
        pass += check_seed(seed);
    if (f)
        (void)fclose(f);
    if (!claim_reach() || pass < seeds)
        return (1);
    return (printf("rule many: %u seeds pass\n", pass) < 0);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (printf("give a file of seeds\n"), 2);
    many_get()->seeds = argv[1];
    return (rows_run(run));
}
