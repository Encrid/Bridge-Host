/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "serves.h"

static const char FORBIDDEN[] = "HTTP/1.1 403 Forbidden\r\n";

static bool draw_headers(os_socket_t *c)
{
    static const char *const ORIGINS[] = { "null", "http://a.example",
        "http://localhost", "http://127.0.0.1:80" };
    const uint32_t hosts = serves_pick(8) ? 1 : 2 * serves_pick(2);
    bool good = true;

    for (uint32_t i = 0; i < hosts; i++) {
        if (serves_pick(2))
            serves_say(c, "X-Origin: a%u\r\n", i);
        good = serves_draw_host(c) && good;
    }
    if (serves_pick(3))
        return (good);
    serves_say(c, "%s: %s\r\n", serves_pick(2) ? "Origin" : "oRIGIN",
        ORIGINS[serves_pick(4)]);
    return (false);
}

static bool draw_request(os_socket_t *c)
{
    bool good = false;

    serves_say(c, "POST / HTTP/1.1\r\n");
    good = draw_headers(c);
    serves_say(c, "Content-Length: 2\r\n\r\n{}");
    return (good);
}

static bool reads_past(const os_socket_t *c)
{
    const size_t len = serves_pick((uint32_t)c->len);
    char head[SERVES_TEXT + 1] = "";
    bool before = false;

    memcpy(head, c->ask, len);
    before = inspector_http_is_host(head, len);
    memset(head + len, '1', SERVES_TEXT - len);
    return (inspector_http_is_host(head, len) != before);
}

static bool needs_return(const os_socket_t *c)
{
    char head[SERVES_TEXT + 1] = "";
    size_t len = 0;

    for (size_t i = 0; i < c->len; i++)
        if (c->ask[i] != '\r')
            head[len++] = c->ask[i];
    return (inspector_http_is_host(head, len)
        != inspector_http_is_host(c->ask, c->len));
}

const char *serves_check_hosts(void)
{
    static const uint8_t PLACES[3][4] = { { 127, 0, 0, 1 }, { 0, 0, 0, 0 },
        { 10, 1, 2, 3 } };
    serves_t *g = serves_get();
    os_socket_t *c = g->client;
    bool good = false;

    serves_draw_config();
    memcpy(g->config.address, PLACES[serves_pick(3)], 4);
    g->config.remote = true;
    g->clients = 1;
    good = draw_request(c);
    g->reach[good]++;
    if (needs_return(c) || reads_past(c) || !serves_run())
        return ("the bytes after a line change its host, or it gets no end");
    if (!strncmp(c->got, "HTTP/1.1 200 ", 13) != (good != g->mutant))
        return (good ? "a request of a right host is refused"
            : "a request of a browser or of another host is answered");
    return (good || !strncmp(c->got, FORBIDDEN, sizeof(FORBIDDEN) - 1)
        ? nullptr : "a refused request gets another status");
}
