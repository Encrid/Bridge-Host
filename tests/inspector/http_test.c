/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "world_fake.h"

static int read_request(int count, char **words)
{
    static char text[RPC_TEXT_MOST];
    inspector_http_t h = {};
    int result = 0;

    rpc_join(text, count, words, 3);
    result = inspector_http_read(text, strlen(text), strtoul(words[2],
        nullptr, 10), &h);
    printf("http: %d, status %d, body %zu, length %zu\n", result, h.status,
        h.body, h.body_len);
    if (!result)
        printf("body: %.*s\n", (int)h.body_len, text + h.body);
    return (0);
}

static int read_long(char **words)
{
    size_t len = strtoul(words[2], nullptr, 10);
    char *text = malloc(len + 1);
    inspector_http_t h = {};
    int result = 0;

    if (!text)
        return (1);
    memset(text, 'a', len);
    memcpy(text, "POST / HTTP/1.1\r\n", 17);
    result = inspector_http_read(text, len, 16, &h);
    printf("http: %d, status %d\n", result, h.status);
    free(text);
    return (0);
}

static int write_head(char **words)
{
    char out[256] = "";
    size_t cap = strtoul(words[4], nullptr, 10);
    size_t n = inspector_http_write_head(atoi(words[2]), strtoul(words[3],
        nullptr, 10), out, cap < sizeof(out) ? cap : sizeof(out));

    printf("head: %s", n ? "" : "none\n");
    for (size_t i = 0; i < n; i++)
        printf("%s", out[i] == '\r' ? "\\r" : (char [2]){ out[i], 0 });
    return (0);
}

int http_test_run(int count, char **words)
{
    if (count >= 4 && !strcmp(words[1], "http"))
        return (read_request(count, words));
    if (count == 3 && !strcmp(words[1], "long"))
        return (read_long(words));
    if (count == 5 && !strcmp(words[1], "head"))
        return (write_head(words));
    return (world_test_run(count, words));
}
