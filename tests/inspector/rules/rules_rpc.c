/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "rules_rpc.h"

static const char *const PARSE[] = { "valid", "cut", "tail", "deep",
    "shallow", "over", "fit" };
static const char *const REQUEST[] = { "batch", "scalar", "id", "jsonrpc",
    "method", "bytes", "empty-batch", "method-kind" };
static const char *const METHOD[] = { "name", "escape" };
static const char *const PARAMS[] = { "params", "from", "most" };
static const char *const ID[] = { "number", "string", "null", "none" };

static const rule_t RULES[] = {
    { "parse", rule_parse, PARSE, 7 },
    { "request", rule_request, REQUEST, 8 },
    { "method", rule_method, METHOD, 2 },
    { "params", rule_params, PARAMS, 3 },
    { "id", rule_id, ID, 4 }
};

static const char *seeds_at(const char *set)
{
    static const char *path = nullptr;

    if (set)
        path = set;
    return (path);
}

static bool check_reach(const rule_t *rule, const uint32_t *reach)
{
    bool all = true;

    for (int i = 0; i < rule->count; i++) {
        printf("reach %s: %s %u\n", rule->name, rule->items[i], reach[i]);
        if (!reach[i])
            printf("seed all: %s never reached %s\n", rule->name,
                rule->items[i]);
        all = all && reach[i];
    }
    return (all);
}

static int run_seeds(const rule_t *rule, FILE *f, const char *mutant)
{
    static gen_t g;
    uint32_t reach[RULES_REACH] = {};
    unsigned long long seed = 0;
    int seeds = 0;
    bool pass = true;

    while (pass && fscanf(f, "%llu", &seed) == 1) {
        g = (gen_t){ .state = seed * 2'685'821'657'736'338'717ULL | 1,
            .mutant = mutant, .reach = reach };
        for (int i = 0; pass && i < RULES_TRIES; i++)
            pass = rule->check(&g);
        if (!pass)
            printf("seed %llu: %s\n", seed, g.fault);
        seeds++;
    }
    fclose(f);
    pass = check_reach(rule, reach) && pass;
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
