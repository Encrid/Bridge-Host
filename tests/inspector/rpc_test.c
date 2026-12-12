/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpc_test.h"

static int get_refuse(const char *word)
{
    if (!strcmp(word, "refuse"))
        return (1);
    if (!strcmp(word, "many"))
        return (3);
    return (strcmp(word, "nousage") ? 0 : 2);
}

static void show(const char *out, size_t n)
{
    if (n)
        printf("answer: %.*s\n", (int)n, out);
    else
        printf("answer: none\n");
}

static int answer(int count, char **words)
{
    static char text[RPC_TEXT_MOST];
    int refuse = get_refuse(words[2]);
    inspector_source_t source = rpc_get_source(&refuse, words[2]);
    inspector_config_t c = { &source, (uint32_t)atoi(words[4]), 8, 2, 256,
        (uint32_t)atoi(words[3]), 0, nullptr };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);
    const char *out = nullptr;
    size_t n = 0;

    if (!in) {
        printf("open: %s\n", why);
        return (1);
    }
    rpc_join(text, count, words, 5);
    n = inspector_answer(in, text, strlen(text), &out);
    show(out, n);
    inspector_close(in);
    return (0);
}

static int open_one(char **words)
{
    int refuse = 0;
    inspector_source_t source = rpc_get_source(&refuse, "full");
    inspector_config_t c = { strcmp(words[2], "null") ? &source : nullptr,
        (uint32_t)atoi(words[3]), (uint32_t)atoi(words[4]), 0, 0, 0, 0,
        nullptr };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);

    printf("open: %s\n", in ? "taken" : why);
    inspector_close(in);
    return (in == nullptr);
}

int rpc_test_run(int count, char **words)
{
    if (count >= 6 && !strcmp(words[1], "rpc"))
        return (answer(count, words));
    if (count == 5 && !strcmp(words[1], "open"))
        return (open_one(words));
    return (http_test_run(count, words));
}
