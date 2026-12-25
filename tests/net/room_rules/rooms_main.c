/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <stdio.h>
#include <string.h>

#include "rooms.h"
#include "rows.h"

static const rooms_rule_t RULES[] = {
    { "replicas", rooms_replicas, "wrong", { "few",
        "rings-past-32-bits" } },
    { "edits", rooms_edits, "wrong", { "few", "past-32-bits" } },
    { "streams", rooms_streams, "wrong", { "few", "past-32-bits" } },
    { "window", rooms_window, "wrong", { "few", "past-32-bits" } }
};
constexpr uint32_t RULE_COUNT = sizeof(RULES) / sizeof(RULES[0]);

static bool read_seeds(const char *path)
{
    rooms_t *g = rooms_get();
    FILE *f = fopen(path, "r");
    unsigned long long s = 0;

    if (!f)
        return (false);
    while (g->count < ROOMS_SEEDS && fscanf(f, "%llu", &s) == 1)
        g->seeds[g->count++] = s ? s : 1;
    (void)fclose(f);
    return (g->count > 0);
}

static bool claim_reach(const rooms_rule_t *rule)
{
    rooms_t *g = rooms_get();
    bool all = g->reach[0] && g->reach[1];

    for (int i = 0; i < 2; i++) {
        printf("reach %s: %s %u\n", rule->name, rule->reach[i], g->reach[i]);
        g->reach[i] = 0;
    }
    if (!all)
        printf("seed all: %s never reached one of them\n", rule->name);
    return (all);
}

static int run_rule(const rooms_rule_t *rule, bool mutant)
{
    const rooms_t *g = rooms_get();
    const char *fault = nullptr;
    uint32_t pass = 0;

    for (uint32_t i = 0; i < g->count; i++) {
        fault = rule->check(g->seeds[i], mutant);
        if (fault)
            printf("seed %llu: %s\n", (unsigned long long)g->seeds[i], fault);
        pass += !fault;
    }
    if (!claim_reach(rule) || pass != g->count)
        return (1);
    printf("rule %s: %u seeds pass\n", rule->name, pass);
    return (0);
}

static int run_row(int count, char **words)
{
    for (uint32_t i = 0; count >= 2 && i < RULE_COUNT; i++)
        if (!strcmp(words[1], RULES[i].name) && (count == 2
            || !strcmp(words[2], RULES[i].mutant)))
            return (run_rule(&RULES[i], count > 2));
    printf("no such rule or mutant\n");
    return (2);
}

int main(int argc, char **argv)
{
    if (argc != 2 || !read_seeds(argv[1]))
        return (printf("give the path of a file of seeds\n"), 2);
    return (rows_run(run_row));
}
