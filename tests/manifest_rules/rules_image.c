/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_image.h"
#include "rows.h"

static const char *const FORMAT_ITEMS[] = { "pe", "elf", "macho", "wasm",
    "identity127", "bytes65536" };

static const char *const EDIT_ITEMS[] = { "pe", "elf", "macho", "wasm",
    "refused" };

static const char *const REFUSE_ITEMS[REFUSALS] = { "magic", "name", "zero",
    "empty", "abi_key", "identity_colon", "identity128", "twice",
    "pinned_value", "abi_past", "abi_negative", "abi_zero", "bytes65537" };

static const rule_t RULES[] = {
    { "read", rule_read, FORMAT_ITEMS, "past", FORMATS + 2 },
    { "cut", rule_cut, FORMAT_ITEMS, "short", FORMATS },
    { "refuse", rule_refuse, REFUSE_ITEMS, "none", REFUSALS },
    { "own", rule_own, FORMAT_ITEMS, "other", FORMATS },
    { "edits", rule_edits, EDIT_ITEMS, "deaf", FORMATS + 1 }
};

static seeds_t *get_seeds(void)
{
    static seeds_t seeds;

    return (&seeds);
}

static bool reach_all(const rule_t *rule, const gen_t *g)
{
    bool all = true;

    for (int i = 0; i < rule->item_count; i++) {
        printf("reach %s: %s %u\n", rule->name, rule->items[i], g->reach[i]);
        if (!g->reach[i])
            printf("seed all: %s never reached %s\n", rule->name,
                rule->items[i]);
        all = all && g->reach[i];
    }
    return (all);
}

static int run_rule(const rule_t *rule, bool mutant)
{
    const seeds_t *seeds = get_seeds();
    gen_t g = {};
    bool pass = true;

    for (int i = 0; i < seeds->count; i++) {
        g.state = seeds->seeds[i] * 2 + 1;
        pass = rule->check(&g, seeds->seeds[i], mutant) && pass;
    }
    if (!reach_all(rule, &g) || !pass)
        return (1);
    printf("rule %s: %d seeds pass\n", rule->name, seeds->count);
    return (0);
}

static int run(int count, char **given)
{
    for (size_t r = 0; r < sizeof(RULES) / sizeof(RULES[0]); r++)
        if (count >= 2 && !strcmp(given[1], RULES[r].name))
            return (count > 2 && strcmp(given[2], RULES[r].mutant)
                ? (printf("no mutant: %s\n", given[2]), 2)
                : run_rule(&RULES[r], count > 2));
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
