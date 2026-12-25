/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rows.h"
#include "rules_world.h"

static world_rules_t *state(void)
{
    static world_rules_t w;

    return (&w);
}

static int check(const char *rule, world_rule_fn_t fn, bool mutant,
    int tries)
{
    world_rules_t *w = state();
    const char *f = nullptr;
    uint64_t x = 0;

    for (int s = 0; s < w->seed_count; s++) {
        x = w->seeds[s] ? w->seeds[s] : 1;
        for (int t = 0; !f && t < tries; t++) {
            w->force = s == 0 ? t : -1;
            f = fn(w, &x, mutant);
        }
        if (f)
            return (printf("seed %" PRIu64 ": %s\n", w->seeds[s], f), 1);
    }
    if (world_reach_check(w, rule))
        return (1);
    printf("rule %s: %d seeds pass\n", rule, w->seed_count);
    return (0);
}

static int run(int count, char **words)
{
    const char *m = count > 2 ? words[2] : "";

    if (count < 2)
        return (2);
    state()->reach_count = 0;
    if (!strcmp(words[1], "page"))
        world_reach_expect(state(), WORLD_PAGE_REACH, WORLD_PAGE_REACH_COUNT);
    if (!strcmp(words[1], "name"))
        world_reach_expect(state(), WORLD_NAME_REACH, WORLD_NAME_REACH_COUNT);
    if (!strcmp(words[1], "refuse"))
        world_reach_refusals(state());
    if (!strcmp(words[1], "page"))
        return (check("page", world_page_fault, !strcmp(m, "wide"), TRIES));
    if (!strcmp(words[1], "name"))
        return (check("name", world_name_fault, !strcmp(m, "loose"),
            TRIES));
    if (!strcmp(words[1], "refuse"))
        return (check("refuse", world_refuse_fault, !strcmp(m, "swap"),
            (int)state()->refusal_count));
    return (2);
}

static int read_seeds(world_rules_t *w, const char *path)
{
    FILE *f = fopen(path, "r");
    unsigned long long v = 0;

    if (!f)
        return (printf("no seeds file\n"), 1);
    while (w->seed_count < SEEDS_MOST && fscanf(f, "%llu", &v) == 1)
        w->seeds[w->seed_count++] = (uint64_t)v;
    (void)fclose(f);
    return (w->seed_count ? 0 : (printf("no seeds\n"), 1));
}

int main(int argc, char **argv)
{
    if (argc < 3 || read_seeds(state(), argv[1])
        || world_read_refusals(state(), argv[2]))
        return (1);
    return (rows_run(run));
}
