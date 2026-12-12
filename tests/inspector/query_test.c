/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bridge_host_inspector.h"
#include "rows.h"
#include "rpc_test.h"

constexpr uint32_t TERMS_MOST = 8;
constexpr size_t TEXT_MOST = 4096;
static const char *const TYPES[] = {
    "game:Body", "game:Speed", "game:Tag", "bridge-host:a.b_c"
};
constexpr uint32_t TYPE_COUNT = sizeof(TYPES) / sizeof(TYPES[0]);
static const char *const ACCESS[] = { "unset", "read", "write" };
static const char *const OPERS[] = { "unset", "and", "not", "optional",
    "changed", "or", "target-and", "target-not" };

static uint32_t find_type(void *, const char *name, uint32_t len)
{
    if (len == INSPECTOR_NAME_MOST)
        return (TYPE_COUNT);
    for (uint32_t i = 0; i < TYPE_COUNT; i++)
        if (strlen(TYPES[i]) == len && !strncmp(TYPES[i], name, len))
            return (i);
    return (INSPECTOR_NO_SLOT);
}

static void join(char *text, int count, char **words, int from)
{
    text[0] = '\0';
    for (int i = from; i < count; i++) {
        if (i > from)
            strcat(text, " ");
        strcat(text, strcmp(words[i], "<tab>") ? words[i] : "\t");
    }
}

static int compile(int count, char **words, uint32_t most)
{
    static char text[TEXT_MOST];
    bridge_term_t terms[TERMS_MOST] = {};
    inspector_names_t names = { find_type, nullptr };
    inspector_query_t q = { &names, terms, most, 0, {} };
    int result;

    join(text, count, words, 2 + (most != TERMS_MOST));
    result = inspector_compile(text, &q);
    if (result)
        printf("fault: %s (column %u)\n", q.fault.text, q.fault.column);
    printf("terms: %u\n", q.count);
    for (uint32_t i = 0; i < q.count; i++) {
        printf("term: %u %s %s", terms[i].slot, ACCESS[terms[i].access],
            OPERS[terms[i].oper]);
        if (terms[i].oper >= BRIDGE_TARGET_AND)
            printf(" up %u", terms[i].field);
        printf("\n");
    }
    return (result);
}

static int run(int count, char **words)
{
    if (count > 1 && !strcmp(words[1], "query"))
        return (compile(count, words, TERMS_MOST));
    if (count > 3 && !strcmp(words[1], "most"))
        return (compile(count, words, (uint32_t)atoi(words[2])));
    return (rpc_test_run(count, words));
}

int main(int argc, char **argv)
{
    return (argc > 1 ? run(argc, argv) : rows_run(run));
}
