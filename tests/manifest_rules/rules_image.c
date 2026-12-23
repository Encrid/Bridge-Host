/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_image.h"
#include "rows.h"

static const rule_t RULES[] = { { "read", rule_read }, { "cut", rule_cut },
    { "refuse", rule_refuse } };

static seeds_t *get_seeds(void)
{
    static seeds_t seeds;

    return (&seeds);
}

static int run_rule(const rule_t *rule, bool mutant)
{
    const seeds_t *seeds = get_seeds();
    gen_t g;

    for (int i = 0; i < seeds->count; i++) {
        g.state = seeds->seeds[i] * 2 + 1;
        if (!rule->check(&g, seeds->seeds[i], mutant))
            return (1);
    }
    printf("rule %s: %d seeds pass\n", rule->name, seeds->count);
    return (0);
}

static int run(int count, char **given)
{
    for (size_t r = 0; r < sizeof(RULES) / sizeof(RULES[0]); r++)
        if (count >= 2 && !strcmp(given[1], RULES[r].name))
            return (run_rule(&RULES[r], count > 2));
    printf("no rule: %s\n", count < 2 ? "" : given[1]);
    return (1);
}

int main(int argc, char **argv)
{
    FILE *file = nullptr;
    unsigned long long seed = 0;
    seeds_t *seeds = get_seeds();

    if (argc > 1)
        file = fopen(argv[1], "r");
    if (!file)
        return (printf("no seeds file\n"), 1);
    while (seeds->count < SEEDS_MOST && fscanf(file, "%llu", &seed) == 1)
        seeds->seeds[seeds->count++] = seed;
    fclose(file);
    return (rows_run(run));
}
