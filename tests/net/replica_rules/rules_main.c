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

static book_t *the_book(void)
{
    static book_t book;

    return (&book);
}

static const char *const CONVERGE_NAMES[] = { "spawn", "hp", "x", "kill",
    "loseacks", "drop", "duplicate", "swap" };

static const char *const REFUSE_NAMES[] = { "short", "version", "kind",
    "empty", "zero", "past", "twice", "entry", "ends", "varint", "base",
    "mask", "range", "delta" };

static uint32_t reached(const char *name, const uint32_t *reach,
    const char *const *names, uint32_t count)
{
    uint32_t never = 0;

    for (uint32_t i = 0; i < count; i++) {
        printf("reach %s: %s %u\n", name, names[i], reach[i]);
        if (!reach[i] && ++never)
            printf("seed all: %s never reached %s\n", name, names[i]);
    }
    return (never);
}

static int verdict(const char *name, bool mutant, bool (*rule)(try_t *),
    bool first)
{
    uint32_t reach[REACH_MOST] = {};
    uint32_t bad = 0;
    const book_t *book = the_book();
    try_t t;

    for (uint32_t i = 0; i < book->n; i++) {
        t = (try_t){ .seed = book->seeds[i], .mutant = mutant };
        if (!rule(&t) && ++bad)
            printf("seed %llu: %s\n", (unsigned long long)t.seed, t.fault);
        for (uint32_t k = 0; k < REACH_MOST; k++)
            reach[k] += t.reach[k];
    }
    bad += first ? reached(name, reach, CONVERGE_NAMES, CONVERGE_REACH)
        : reached(name, reach, REFUSE_NAMES, FAULTS);
    if (bad)
        return (1);
    printf("rule %s: %u seeds pass\n", name, book->n);
    return (0);
}

static int run(int count, char **words)
{
    bool (*rule)(try_t *) = nullptr;

    if (count < 2)
        return (2);
    if (!strcmp(words[1], "converge"))
        rule = converge;
    if (!strcmp(words[1], "refuse"))
        rule = refuse;
    if (!rule)
        return (printf("rule %s: not known\n", words[1]), 2);
    return (verdict(words[1], count > 2, rule, rule == converge));
}

int main(int argc, char **argv)
{
    FILE *f = argc > 1 ? fopen(argv[1], "r") : nullptr;
    unsigned long long seed = 0;
    book_t *book = the_book();

    if (!f)
        return (printf("usage: rules_replica <seeds file>\n"), 2);
    while (book->n < SEEDS_MOST && fscanf(f, "%llu", &seed) == 1)
        book->seeds[book->n++] = seed;
    (void)fclose(f);
    if (!book->n)
        return (printf("the seeds file holds no seed\n"), 2);
    return (rows_run(run));
}
