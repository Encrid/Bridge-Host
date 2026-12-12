/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "serve_test.h"

static size_t take(serve_test_t *t, os_socket_t *c, char *room)
{
    size_t got = 0;
    int64_t n = 0;

    for (uint32_t i = 0; c && n >= 0 && i < SERVE_TRIES; i++) {
        inspector_serve(t->v);
        if (os_socket_wait(c, SERVE_STEP))
            continue;
        n = os_tcp_read(c, room + got, SERVE_ROOM - got);
        got += n > 0 ? (size_t)n : 0;
    }
    return (got);
}

static void show(const char *room, size_t got)
{
    const char *body = strstr(room, "\r\n\r\n");
    const char *end = strstr(room, "\r\n");

    printf("status: %.*s\n", end ? (int)(end - room) : 0, room);
    if (body)
        printf("body: %.*s\n", (int)(got - (size_t)(body + 4 - room)),
            body + 4);
}

void serve_receive(serve_test_t *t, uint32_t client, bool whole)
{
    char *room = calloc(SERVE_ROOM + 1, 1);
    size_t got = room ? take(t, t->c[client], room) : 0;
    const char *size = got > SERVE_LARGE ? "large" : "small";
    bool cut = !room || !strstr(room, "\"next\":null}}");
    const char *end = cut ? "cut" : "whole";

    if (whole && room)
        show(room, got);
    else
        printf("answer: %s, %s\n", size, end);
    free(room);
}

void serve_flood(serve_test_t *t)
{
    static char text[INSPECTOR_HEAD_MOST + 65];

    memset(text, 'a', sizeof(text) - 1);
    memcpy(text, "POST / HTTP/1.1\r\n", 17);
    serve_send(t, 0, text);
    serve_once(t);
    serve_receive(t, 0, true);
}
