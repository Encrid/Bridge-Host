/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "rules.h"

static const rule_t RULES[] = {
    { "quantize", "away", rule_quantize, R_Q_TIE, R_D_EQUAL },
    { "delta", "base", rule_delta, R_D_EQUAL, R_R_CUT },
    { "refuse", "whole", rule_refuse, R_R_CUT, R_L_COUNT0 },
    { "layout", "valid", rule_layout, R_L_COUNT0, R_S_MTU },
    { "schedule", "rise", rule_schedule, R_S_MTU, R_COUNT },
};

static seeds_t *get_seeds(void)
{
    static seeds_t seeds;

    return (&seeds);
}

static int run_rule(const rule_t *rule, bool mutant)
{
    const seeds_t *s = get_seeds();
    char fault[512] = "";
    uint32_t pass = 0;
    rng_t r = {};

    for (uint32_t i = 0; i < s->count; i++) {
        rng_seed(&r, s->seeds[i]);
        fault[0] = '\0';
        if (rule->fn(&r, mutant, fault))
            pass++;
        else
            printf("seed %llu: %s\n", (unsigned long long)s->seeds[i], fault);
    }
    if (!reach_claim(rule->name, rule->first, rule->end) || pass != s->count)
        return (1);
    printf("rule %s: %u seeds pass\n", rule->name, pass);
    return (0);
}

static int run_row(int count, char **words)
{
    for (size_t i = 0; count >= 2 && i < sizeof(RULES) / sizeof(*RULES); i++) {
        if (strcmp(words[1], RULES[i].name))
            continue;
        if (count == 2)
            return (run_rule(&RULES[i], false));
        if (count == 3 && !strcmp(words[2], RULES[i].mutant))
            return (run_rule(&RULES[i], true));
    }
    printf("rules: unknown row\n");
    return (2);
}

static bool read_seeds(const char *path)
{
    seeds_t *s = get_seeds();
    FILE *f = fopen(path, "r");
    unsigned long long seed = 0;

    if (!f)
        return (false);
    while (s->count < RULES_SEEDS_MOST && fscanf(f, "%llu", &seed) == 1)
        s->seeds[s->count++] = seed;
    (void)fclose(f);
    return (s->count > 0);
}

int main(int argc, char **argv)
{
    if (argc != 2 || !read_seeds(argv[1]))
        return (printf("rules: give the path of a file of seeds\n"), 2);
    return (rows_run(run_row));
}
