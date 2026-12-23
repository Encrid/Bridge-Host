/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "serve_test.h"

static os_socket_t *reach(uint16_t port, uint32_t tries)
{
    os_socket_t *c = nullptr;

    for (uint32_t i = 0; i < tries; i++) {
        c = os_tcp_connect(&(os_address_t){ { 127, 0, 0, 1 }, port, {} });
        if (c && !os_tcp_wait_connect(c, SERVE_REACH_NANOS))
            return (c);
        os_socket_close(c);
        serve_pause(SERVE_REACH_NANOS);
    }
    return (nullptr);
}

static void take_answer(os_socket_t *c, char *room)
{
    const char *body = nullptr;
    size_t got = 0;
    int64_t n = 0;

    for (uint32_t i = 0; n >= 0 && i < SERVE_TRIES; i++) {
        if (os_socket_wait(c, SERVE_STEP))
            continue;
        n = os_tcp_read(c, room + got, SERVE_ANSWER - 1 - got);
        got += n > 0 ? (size_t)n : 0;
    }
    room[got] = 0;
    body = strstr(room, "\r\n\r\n");
    printf("got: %s\n", body ? body + 4 : room);
}

static bool post_one(uint16_t port, uint32_t tries, const char *body,
    char *room)
{
    os_socket_t *c = reach(port, tries);
    char head[128] = "";
    int n = snprintf(head, sizeof(head), "POST / HTTP/1.1\r\n"
        "Content-Length: %zu\r\n\r\n", strlen(body));

    if (!c)
        printf("reach: none\n");
    else if (os_tcp_write(c, head, (size_t)n) != n
        || os_tcp_write(c, body, strlen(body)) != (int64_t)strlen(body))
        printf("send: refused\n");
    else
        take_answer(c, room);
    os_socket_close(c);
    return (c != nullptr);
}

static const char *get_body(const char *word, const char *room, char *ask)
{
    const char *at = strstr(room, "\"entities\":[{\"id\":");

    if (strcmp(word, "entity"))
        return (word);
    snprintf(ask, SERVE_ASK, "{\"jsonrpc\":\"2.0\",\"id\":1,"
        "\"method\":\"world.entity\",\"params\":{\"id\":%llu}}",
        at ? strtoull(at + 18, nullptr, 10) : 0);
    return (ask);
}

int serve_post(char **words, int count)
{
    static char room[SERVE_ANSWER];
    char ask[SERVE_ASK] = "";
    uint16_t port = (uint16_t)atoi(words[2]);
    bool reached = true;
    FILE *done = nullptr;
    bool stated = count > 6 && !strcmp(words[4], "reach");
    uint64_t ms = stated ? strtoull(words[5], nullptr, 10) : 0;
    uint64_t tries = stated ? ms * 1'000'000 / (2 * SERVE_REACH_NANOS)
        : SERVE_REACH;

    printf("client: ready\n");
    fflush(stdout);
    for (int i = stated ? 6 : 4; reached && i < count; i++)
        reached = post_one(port, tries ? (uint32_t)tries : 1,
            get_body(words[i], room, ask), room);
    done = fopen(words[3], "wb");
    if (done)
        fclose(done);
    return (reached ? 0 : 1);
}
