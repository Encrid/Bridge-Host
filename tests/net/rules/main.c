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

typedef struct {
    const char *name;
    const char *mutant;
    rule_fn_t fn;
} rule_t;

static const rule_t RULES[] = {
    { "quantize", "away", rule_quantize },
    { "delta", "base", rule_delta },
    { "refuse", "whole", rule_refuse },
    { "layout", "valid", rule_layout },
    { "schedule", "rise", rule_schedule },
};

static uint64_t g_seeds[RULES_SEEDS_MOST];
static uint32_t g_count;

static int run_rule(const rule_t *rule, bool mutant)
{
    char fault[512] = "";
    uint32_t pass = 0;
    rng_t r = {};

    for (uint32_t i = 0; i < g_count; i++) {
        rng_seed(&r, g_seeds[i]);
        fault[0] = '\0';
        if (rule->fn(&r, mutant, fault))
            pass++;
        else
            printf("seed %llu: %s\n", (unsigned long long)g_seeds[i], fault);
    }
    if (pass != g_count)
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
    FILE *f = fopen(path, "r");
    unsigned long long seed = 0;

    if (!f)
        return (false);
    while (g_count < RULES_SEEDS_MOST && fscanf(f, "%llu", &seed) == 1)
        g_seeds[g_count++] = seed;
    (void)fclose(f);
    return (g_count > 0);
}

int main(int argc, char **argv)
{
    if (argc != 2 || !read_seeds(argv[1]))
        return (printf("rules: give the path of a file of seeds\n"), 2);
    return (rows_run(run_row));
}
