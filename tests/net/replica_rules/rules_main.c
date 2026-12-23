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

static int verdict(const char *name, bool mutant,
    bool (*rule)(uint64_t, bool, char *, size_t))
{
    char fault[512];
    uint32_t bad = 0;
    const book_t *book = the_book();

    for (uint32_t i = 0; i < book->n; i++) {
        fault[0] = '\0';
        if (!rule(book->seeds[i], mutant, fault, sizeof(fault)) && ++bad)
            printf("seed %llu: %s\n", (unsigned long long)book->seeds[i],
                fault);
    }
    if (bad)
        return (1);
    printf("rule %s: %u seeds pass\n", name, book->n);
    return (0);
}

static int run(int count, char **words)
{
    bool (*rule)(uint64_t, bool, char *, size_t) = nullptr;

    if (count < 2)
        return (2);
    if (!strcmp(words[1], "converge"))
        rule = converge;
    if (!strcmp(words[1], "refuse"))
        rule = refuse;
    if (!rule)
        return (printf("rule %s: not known\n", words[1]), 2);
    return (verdict(words[1], count > 2, rule));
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
