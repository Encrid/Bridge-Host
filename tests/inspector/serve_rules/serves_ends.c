/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "serves.h"

static void draw_client(os_socket_t *c, uint32_t id)
{
    char body[128] = "";
    const int n = snprintf(body, sizeof(body), "{\"jsonrpc\":\"2.0\","
        "\"id\":%u,\"method\":\"a\"}", id);

    c->ends = serves_pick(2);
    c->whole = !c->ends || serves_pick(4);
    serves_say(c, "POST / HTTP/1.1\r\nContent-Length: %d\r\n\r\n%s", n,
        body);
    if (!c->whole)
        c->len = serves_pick((uint32_t)c->len);
    serves_get()->reach[c->ends]++;
}

static bool is_answered(const os_socket_t *c, uint32_t id)
{
    char text[32] = "";
    const char *body = strstr(c->got, "\r\n\r\n");

    snprintf(text, sizeof(text), "\"id\":%u,", id);
    return (body && !strncmp(c->got, "HTTP/1.1 200 ", 13)
        && strstr(body, text) && c->got[c->written - 1] == '}');
}

const char *serves_check_ends(void)
{
    serves_t *g = serves_get();

    serves_draw_config();
    g->clients = 1 + serves_pick(SERVES_CLIENTS);
    for (uint32_t i = 0; i < g->clients; i++)
        draw_client(&g->client[i], i + 10);
    if (!serves_run())
        return ("a serve answers more than its most, or a client gets no end");
    for (uint32_t i = 0; i < g->clients; i++) {
        if (!g->client[i].whole && g->client[i].written)
            return ("a cut request gets an answer");
        if (g->client[i].whole && is_answered(&g->client[i], i + 10)
            == g->mutant)
            return ("a whole request gets no whole answer");
    }
    return (nullptr);
}
