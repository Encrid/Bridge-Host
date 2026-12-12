/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "serve.h"

void serve_close_slot(serve_slot_t *slot)
{
    os_socket_close(slot->s);
    slot->s = nullptr;
    slot->got = 0;
    slot->sent = 0;
    slot->out_len = 0;
}

static void take_connections(inspector_server_t *v)
{
    os_socket_t *taken = nullptr;

    for (uint32_t i = 0; i < v->connections; i++) {
        if (v->slots[i].s)
            continue;
        if (os_tcp_accept(v->listener, &taken))
            return;
        v->slots[i].s = taken;
    }
}

int inspector_serve(inspector_server_t *v)
{
    uint32_t answered = 0;

    if (!v)
        return (0);
    take_connections(v);
    for (uint32_t i = 0; i < v->connections; i++)
        if (v->slots[i].s)
            answered += serve_slot(v, &v->slots[i], answered < v->requests);
    return ((int)answered);
}

uint16_t inspector_get_port(const inspector_server_t *v)
{
    return (v ? v->port : 0);
}

void inspector_stop(inspector_server_t *v)
{
    if (!v)
        return;
    for (uint32_t i = 0; v->slots && i < v->connections; i++)
        serve_close_slot(&v->slots[i]);
    os_socket_close(v->listener);
    free(v->slots);
    free(v->rooms);
    free(v);
}
