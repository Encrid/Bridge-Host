/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "rules_save.h"

static const rule_t RULES[] = {
    { "roundtrip", seed_roundtrip, "spoil" },
    { "only", seed_only, "all" },
    { "damage", seed_damage, "none" }
};
constexpr uint32_t RULE_COUNT = sizeof(RULES) / sizeof(RULES[0]);

static seeds_t *seeds_get(void)
{
    static seeds_t seeds;

    return (&seeds);
}

static bool read_seeds(const char *path)
{
    seeds_t *g = seeds_get();
    FILE *f = fopen(path, "r");
    unsigned long long s;

    if (!f)
        return (false);
    g->count = 0;
    while (g->count < RULE_SEEDS && fscanf(f, "%llu", &s) == 1)
        g->seeds[g->count++] = s ? s : 1;
    (void)fclose(f);
    return (g->count > 0);
}

static const rule_t *find_rule(int count, char **words)
{
    const rule_t *rule = RULES;

    while (count > 1 && rule < RULES + RULE_COUNT
        && strcmp(rule->name, words[1]))
        rule++;
    return (count < 2 || rule == RULES + RULE_COUNT ? nullptr : rule);
}

static int run(int count, char **words)
{
    const seeds_t *g = seeds_get();
    const rule_t *rule = find_rule(count, words);
    const char *fault;
    bool mutant;
    int broken = 0;

    if (!rule)
        return (printf("no such rule\n"), 2);
    mutant = count > 2 && !strcmp(words[2], rule->mutant);
    for (int i = 0; i < g->count; i++) {
        fault = rule->check(g->seeds[i], mutant);
        if (fault) {
            printf("seed %llu: %s\n", (unsigned long long)g->seeds[i], fault);
            broken++;
        }
    }
    if (!broken)
        printf("rule %s: %d seeds pass\n", rule->name, g->count);
    return (broken ? 1 : 0);
}

int main(int argc, char **argv)
{
    if (argc < 2 || !read_seeds(argv[1]))
        return (printf("no seeds file\n"), 2);
    return (rows_run(run));
}
