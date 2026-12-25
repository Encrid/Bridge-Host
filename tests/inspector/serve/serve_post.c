/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "serve_test.h"

static os_socket_t *reach(uint16_t port)
{
    os_socket_t *c = port ? os_tcp_connect(&(os_address_t){ { 127, 0, 0, 1 },
        port, {} }) : nullptr;

    if (c && !os_tcp_wait_connect(c, SERVE_REACH_NANOS))
        return (c);
    os_socket_close(c);
    return (nullptr);
}

static bool take_answer(serve_host_t *h, os_socket_t *c, char *room)
{
    const char *body = nullptr;
    size_t got = 0;
    int64_t n = 0;

    while (n >= 0 && time(nullptr) < h->end) {
        (void)serve_drain(h, false);
        if (os_socket_wait(c, SERVE_STEP) > 0)
            continue;
        n = os_tcp_read(c, room + got, SERVE_ANSWER - 1 - got);
        got += n > 0 ? (size_t)n : 0;
    }
    room[got] = 0;
    body = strstr(room, "\r\n\r\n");
    serve_tell(h, "got: ", body ? body + 4 : room);
    return (got > 0);
}

static bool post_one(serve_host_t *h, const char *body, char *room)
{
    os_socket_t *c = reach(h->port);
    char head[128] = "";
    int n = snprintf(head, sizeof(head), "POST / HTTP/1.1\r\n"
        "Content-Length: %zu\r\n\r\n", strlen(body));
    bool answered = false;

    if (!c)
        serve_tell(h, "reach: ", "none");
    else if (os_tcp_write(c, head, (size_t)n) != n
        || os_tcp_write(c, body, strlen(body)) != (int64_t)strlen(body))
        serve_tell(h, "send: ", "refused");
    else
        answered = take_answer(h, c, room);
    os_socket_close(c);
    return (answered);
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

bool serve_post(serve_host_t *h, char **bodies, int count)
{
    static char room[SERVE_ANSWER];
    char ask[SERVE_ASK] = "";
    bool answered = true;

    for (int i = 0; answered && i < count; i++)
        answered = post_one(h, get_body(bodies[i], room, ask), room);
    return (answered);
}
