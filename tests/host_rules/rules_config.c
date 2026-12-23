/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rules_config.h"
#include "rows.h"

static rules_fn_t *pick(int count, char **words)
{
    if (count > 1 && !strcmp(words[1], "twice"))
        return (rules_twice);
    if (count > 1 && !strcmp(words[1], "unknown"))
        return (rules_unknown);
    return (nullptr);
}

static int run_seeds(FILE *f, rules_fn_t *rule, bool mutant, int *seeds)
{
    char line[64];
    char fault[RULES_FAULT];
    uint64_t seed = 0;
    int broken = 0;

    while (fgets(line, sizeof(line), f)) {
        seed = strtoull(line, nullptr, 10);
        (*seeds)++;
        fault[0] = '\0';
        if (!rule(seed, mutant, fault)) {
            printf("seed %llu: %s\n", (unsigned long long)seed, fault);
            broken++;
        }
    }
    return (broken);
}

static int run(int count, char **words)
{
    rules_fn_t *rule = pick(count, words);
    FILE *f = fopen(rules_seeds(nullptr), "r");
    int seeds = 0;
    int broken = 0;

    if (!rule || !f)
        return (f ? fclose(f) : 0, printf("no such rule\n"), 2);
    broken = run_seeds(f, rule, count > 2, &seeds);
    fclose(f);
    if (!broken)
        printf("rule %s: %d seeds pass\n", words[1], seeds);
    return (broken ? 1 : 0);
}

int main(int count, char **words)
{
    if (count < 2)
        return (printf("give the path of the seeds\n"), 2);
    (void)rules_seeds(words[1]);
    return (rows_run(run));
}
