/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "rules_rpc.h"

static const rule_t RULES[] = {
    { "parse", rule_parse },
    { "request", rule_request },
    { "method", rule_method },
    { "params", rule_params },
    { "id", rule_id }
};

static const char *seeds_at(const char *set)
{
    static const char *path = nullptr;

    if (set)
        path = set;
    return (path);
}

static int run_seeds(const rule_t *rule, FILE *f, const char *mutant)
{
    static gen_t g;
    unsigned long long seed = 0;
    int seeds = 0;
    bool pass = true;

    while (pass && fscanf(f, "%llu", &seed) == 1) {
        g = (gen_t){ .state = seed * 2'685'821'657'736'338'717ULL | 1,
            .mutant = mutant };
        for (int i = 0; pass && i < RULES_TRIES; i++)
            pass = rule->check(&g);
        if (!pass)
            printf("seed %llu: %s\n", seed, g.fault);
        seeds++;
    }
    fclose(f);
    if (pass)
        printf("rule %s: %d seeds pass\n", rule->name, seeds);
    return (!pass);
}

static int run(int count, char **words)
{
    const rule_t *rule = nullptr;
    FILE *f = fopen(seeds_at(nullptr), "r");

    for (size_t i = 0; count >= 2 && i < sizeof(RULES) / sizeof(RULES[0]);
        i++)
        if (!strcmp(words[1], RULES[i].name))
            rule = &RULES[i];
    if (rule && f)
        return (run_seeds(rule, f, count >= 3 ? words[2] : nullptr));
    printf("no rule or no seeds\n");
    if (f)
        fclose(f);
    return (2);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (printf("usage: inspector-rules <seeds>\n"), 2);
    (void)seeds_at(argv[1]);
    return (rows_run(run));
}
