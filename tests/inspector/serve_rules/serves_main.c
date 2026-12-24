/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <stdio.h>
#include <string.h>

#include "serves.h"
#include "rows.h"

static const serves_rule_t RULES[] = {
    { "hosts", serves_check_hosts, "wrong", { "refused", "answered" } },
    { "ends", serves_check_ends, "wrong", { "open", "closed-side" } }
};
constexpr uint32_t RULE_COUNT = sizeof(RULES) / sizeof(RULES[0]);

static bool read_seeds(const char *path)
{
    serves_t *g = serves_get();
    FILE *f = fopen(path, "r");
    unsigned long long s = 0;

    if (!f)
        return (false);
    while (g->seed_count < SERVES_SEEDS && fscanf(f, "%llu", &s) == 1)
        g->seeds[g->seed_count++] = s ? s : 1;
    (void)fclose(f);
    return (g->seed_count > 0);
}

static bool claim_reach(const serves_rule_t *rule)
{
    serves_t *g = serves_get();
    bool all = true;

    for (uint32_t i = 0; i < 2; i++) {
        printf("reach %s: %s %u\n", rule->name, rule->reach[i], g->reach[i]);
        if (!g->reach[i])
            printf("seed all: %s never reached %s\n", rule->name,
                rule->reach[i]);
        all = all && g->reach[i];
        g->reach[i] = 0;
    }
    return (all);
}

static int run_rule(const serves_rule_t *rule)
{
    serves_t *g = serves_get();
    const char *fault = nullptr;
    uint32_t pass = 0;

    for (uint32_t i = 0; i < g->seed_count; i++) {
        g->x = g->seeds[i];
        fault = nullptr;
        for (uint32_t t = 0; !fault && t < SERVES_TRIALS; t++)
            fault = rule->check();
        if (fault)
            printf("seed %llu: %s\n", (unsigned long long)g->seeds[i], fault);
        pass += !fault;
    }
    if (!claim_reach(rule) || pass != g->seed_count)
        return (1);
    printf("rule %s: %u seeds pass\n", rule->name, pass);
    return (0);
}

static int run_row(int count, char **words)
{
    for (uint32_t i = 0; count >= 2 && i < RULE_COUNT; i++) {
        serves_get()->mutant = count > 2;
        if (!strcmp(words[1], RULES[i].name) && (count == 2
            || !strcmp(words[2], RULES[i].mutant)))
            return (run_rule(&RULES[i]));
    }
    printf("no such rule or mutant\n");
    return (2);
}

int main(int argc, char **argv)
{
    if (argc != 2 || !read_seeds(argv[1]))
        return (printf("give the path of a file of seeds\n"), 2);
    return (rows_run(run_row));
}
