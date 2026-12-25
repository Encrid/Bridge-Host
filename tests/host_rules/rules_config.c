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

static const rules_rule_t RULES[] = {
    { "twice", rules_twice, "none", { "refused", "one-key", "twenty-keys" } },
    { "unknown", rules_unknown, "known",
        { "refused", "long-key", "short-key", "first-line",
            "known-key-in-unknown-table" } },
    { "levels", rules_levels, "less", { "32-levels", "more-levels",
        "lists", "tables", "later-line" } },
    { "texts", rules_texts, "other", { "read", "no-end",
        "more-than-100" } },
    { "default", rules_default, "other", { "list", "table",
        "more-than-1500-bytes", "1-member", "empty-table",
        "block-refused" } },
    { "presets", rules_presets, "flat", { "256-files", "257-files",
        "clash", "local-file", "file-named-again" } },
};

static const rules_rule_t *pick(int count, char **words)
{
    for (size_t i = 0; count > 1 && i < sizeof(RULES) / sizeof(*RULES); i++)
        if (!strcmp(words[1], RULES[i].name))
            return (&RULES[i]);
    return (nullptr);
}

static int run_seeds(FILE *f, const rules_rule_t *rule, rules_try_t *t)
{
    char line[64];
    int broken = 0;

    while (fgets(line, sizeof(line), f)) {
        t->seed = strtoull(line, nullptr, 10);
        t->fault[0] = '\0';
        if (!rule->check(t)) {
            printf("seed %llu: %s\n", (unsigned long long)t->seed, t->fault);
            broken++;
        }
        t->index++;
    }
    return (broken);
}

static int say_reach(const rules_rule_t *rule, const uint32_t *reach)
{
    int never = 0;

    for (int i = 0; i < RULES_REACH && rule->reach[i]; i++) {
        printf("reach %s: %s %u\n", rule->name, rule->reach[i], reach[i]);
        if (!reach[i])
            printf("seed all: %s never reached %s\n", rule->name,
                rule->reach[i]);
        never += !reach[i];
    }
    return (never);
}

static int run(int count, char **words)
{
    const rules_rule_t *rule = pick(count, words);
    FILE *f = fopen(rules_seeds(nullptr), "r");
    uint32_t reach[RULES_REACH] = {};
    const bool cut = count == 4 && !strcmp(words[2], "cut");
    rules_try_t t = { .mutant = count == 3, .reach = reach };
    int broken = 0;

    rules_set_cut(cut ? words[3] : "");
    if (!rule || !f || (count > 2 && !cut && strcmp(words[2], rule->mutant)))
        return (f ? fclose(f) : 0, printf("no such rule or mutant\n"), 2);
    broken = run_seeds(f, rule, &t);
    fclose(f);
    broken += say_reach(rule, reach);
    if (!broken)
        printf("rule %s: %u seeds pass\n", rule->name, t.index);
    return (broken ? 1 : 0);
}

int main(int count, char **words)
{
    if (count < 2)
        return (printf("give the path of the seeds\n"), 2);
    (void)rules_seeds(words[1]);
    if (count > 2)
        return (run(count - 1, words + 1));
    return (rows_run(run));
}
