/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "limits.h"
#include "rows.h"
#include "rules_save.h"

static const rule_t RULES[] = {
    { "roundtrip", seed_roundtrip, "spoil",
        { "kept-ids", "new-ids", "bit-on", "bit-off" } },
    { "only", seed_only, "all", { "1-id", "2-ids", "3-ids", nullptr } },
    { "damage", seed_damage, "none", { "cut", "flip", "past-len", nullptr } },
    { "remap", seed_remap, "lost",
        { "to-saved", "outside", "zero", "kept-saved" } },
    { "inside", seed_inside, "wrong", { "right", "past-its-end", "size-0",
        nullptr } },
    { "heads", seed_heads, "wrong", { "in-the-room", "past-the-room", nullptr,
        nullptr } },
    { "arrays", seed_arrays, "wrong", {} },
    { "paths", seed_paths, "wrong", { "few", "many", nullptr, nullptr } },
    { "refs", seed_refs, "wrong", { "few", "many", nullptr, nullptr } },
    { "losses", seed_losses, "wrong", { "cut", "whole", "not-named",
        nullptr } },
    { "quotes", seed_quotes, "whole", { "end-comma", "no-space", "no-comma",
        "no-quote" } },
    { "rows", seed_rows, "wrong", { "few", "past-32-bits", nullptr,
        nullptr } },
    { "tables", seed_tables, "wrong", { "few", "past-32-bits", nullptr,
        nullptr } },
    { "items", seed_items, "wrong", { "few", "past-32-bits", nullptr,
        nullptr } }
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
    bool mutant = rule && count > 2 && !strcmp(words[2], rule->mutant);
    int broken = 0;

    rule_reach()->cut = count == 4 ? words[3] : "";
    if (!rule || (count > 2 && !mutant && strcmp(words[2], "cut")))
        return (printf("no such rule or mutant\n"), 2);
    for (int i = 0; i < g->count; i++) {
        rule_reach()->index = i;
        fault = rule->check(g->seeds[i], mutant);
        broken += fault != nullptr;
        if (fault)
            printf("seed %llu: %s\n", (unsigned long long)g->seeds[i], fault);
    }
    broken += rule_reach_check(rule);
    if (broken)
        return (1);
    return (printf("rule %s: %d seeds pass\n", rule->name, g->count), 0);
}

int main(int argc, char **argv)
{
    if (argc < 2 || !read_seeds(argv[1]))
        return (printf("no seeds file\n"), 2);
    rule_reach()->steps = argc > 2 ? strtoull(argv[2], nullptr, 10) : 1U << 26;
    return (rows_run(run));
}
