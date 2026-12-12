/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "serve_test.h"

bool serve_open(serve_test_t *t, const serve_plan_t *p)
{
    static inspector_source_t source;
    inspector_config_t c = { &source, 64, (uint32_t)p->rows,
        (uint32_t)p->rows, p->bytes, SERVE_ROOM, 0, nullptr };
    inspector_socket_t s = { { 127, 0, 0, 1 }, 0, false, 0, p->connections,
        p->requests, p->write };
    char why[INSPECTOR_WHY_MOST] = "";

    t->rows = p->rows;
    source = serve_get_source(&t->rows);
    t->in = inspector_open(&c, why);
    t->v = t->in ? inspector_listen(t->in, &s, why) : nullptr;
    if (!t->v)
        printf("open: %s\n", why);
    for (uint32_t i = 0; t->v && i < SERVE_CLIENTS; i++) {
        t->c[i] = os_tcp_connect(&(os_address_t){ { 127, 0, 0, 1 },
            inspector_get_port(t->v), {} });
        if (t->c[i] && os_tcp_wait_connect(t->c[i], SERVE_SETTLE))
            printf("connect: refused\n");
    }
    return (t->v != nullptr);
}

void serve_close(serve_test_t *t)
{
    for (uint32_t i = 0; i < SERVE_CLIENTS; i++)
        os_socket_close(t->c[i]);
    inspector_stop(t->v);
    inspector_close(t->in);
}

bool serve_send(serve_test_t *t, uint32_t client, const char *text)
{
    size_t len = strlen(text);
    int64_t n = t->c[client] ? os_tcp_write(t->c[client], text, len) : -1;

    if (n != (int64_t)len)
        printf("send: %lld\n", (long long)n);
    return (n == (int64_t)len);
}

void serve_pause(uint64_t nanos)
{
    os_socket_t *idle = os_tcp_listen(&(os_address_t){ { 127, 0, 0, 1 }, 0,
        {} }, 1);

    if (idle && os_socket_wait(idle, nanos) < 0)
        printf("pause: refused\n");
    os_socket_close(idle);
}

void serve_once(serve_test_t *t)
{
    serve_pause(SERVE_SETTLE);
    printf("serve: %d\n", inspector_serve(t->v));
}
