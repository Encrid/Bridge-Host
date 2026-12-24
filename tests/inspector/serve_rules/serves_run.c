/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "serves.h"

static bool is_done(void)
{
    const serves_t *g = serves_get();
    uint32_t closed = 0;

    for (uint32_t i = 0; i < g->clients; i++)
        closed += g->client[i].closed;
    return (closed == g->clients);
}

void serves_draw_config(void)
{
    serves_t *g = serves_get();

    memset(g->client, 0, sizeof(g->client));
    g->config = (inspector_socket_t){ { 127, 0, 0, 1 }, 0, false, 0,
        1 + serves_pick(4), 1 + serves_pick(3), 1 + serves_pick(300) };
}

bool serves_run(void)
{
    serves_t *g = serves_get();
    const inspector_source_t source = {};
    const inspector_config_t c = { &source, 64, 1, 0, 0, 0, 0, nullptr };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);
    inspector_server_t *v = in ? inspector_listen(in, &g->config, why)
        : nullptr;
    bool good = v != nullptr;

    for (uint32_t i = 0; good && i < SERVES_ROUNDS && !is_done(); i++) {
        g->answers = 0;
        good = inspector_serve(v) >= 0 && g->answers <= g->config.requests;
    }
    good = good && is_done();
    inspector_stop(v);
    inspector_close(in);
    return (good);
}
