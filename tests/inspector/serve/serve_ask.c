/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "serve_test.h"

static const char MODULES[] = "POST / HTTP/1.1\r\nContent-Length: 61\r\n"
    "\r\n{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"world.modules\","
    "\"params\":{}}";
static const char QUIET[] = "POST / HTTP/1.1\r\nContent-Length: 42\r\n"
    "\r\n{\"jsonrpc\":\"2.0\",\"method\":\"world.modules\"}";

static serve_plan_t get_plan(const char *kind)
{
    serve_plan_t p = { 4, 4, 0, 1, SERVE_WRITE };

    if (!strcmp(kind, "bound") || !strcmp(kind, "full"))
        p.requests = 1;
    if (!strcmp(kind, "full") || !strcmp(kind, "gone"))
        p.connections = 1;
    if (!strcmp(kind, "flood"))
        p.bytes = 64;
    if (!strcmp(kind, "big"))
        p.rows = SERVE_BIG;
    return (p);
}

static void ask_two(serve_test_t *t, const char *kind)
{
    bool gone = !strcmp(kind, "gone");

    if (gone)
        os_socket_close(t->c[0]);
    if (gone)
        t->c[0] = nullptr;
    if (!gone && !serve_send(t, 0, MODULES))
        return;
    if (!strcmp(kind, "pair") || !strcmp(kind, "bound")
        || !strcmp(kind, "full") || gone)
        serve_send(t, 1, MODULES);
    serve_once(t);
    serve_once(t);
    serve_receive(t, strcmp(kind, "lone") ? 1 : 0, true);
}

static const char *get_text(const char *kind)
{
    if (!strcmp(kind, "get"))
        return ("GET / HTTP/1.1\r\n\r\n");
    if (!strcmp(kind, "quiet"))
        return (QUIET);
    return (strcmp(kind, "none") ? MODULES : nullptr);
}

static void ask_one(serve_test_t *t, const char *kind)
{
    const char *text = get_text(kind);

    if (!strcmp(kind, "split")) {
        serve_send(t, 0, "POST / HTTP/1.1\r\nContent-Length: 61\r\n");
        serve_once(t);
        text = MODULES + 37;
    }
    if (text)
        serve_send(t, 0, text);
    serve_once(t);
    serve_receive(t, 0, strcmp(kind, "big"));
}

int serve_ask(const char *kind)
{
    serve_plan_t p = get_plan(kind);
    serve_test_t t = {};

    if (serve_open(&t, &p) && !strcmp(kind, "flood"))
        serve_flood(&t);
    else if (t.v && (!strcmp(kind, "pair") || !strcmp(kind, "bound")
        || !strcmp(kind, "full") || !strcmp(kind, "gone")
        || !strcmp(kind, "lone")))
        ask_two(&t, kind);
    else if (t.v)
        ask_one(&t, kind);
    serve_close(&t);
    return (0);
}
