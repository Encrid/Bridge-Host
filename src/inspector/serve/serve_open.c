/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "serve.h"

static const char *check_counts(const inspector_socket_t *s)
{
    if (!s->connections)
        return ("connections is 0: from 1");
    if (!s->requests)
        return ("requests is 0: from 1");
    return (s->write ? nullptr : "write is 0: from 1");
}

static bool check_socket(const inspector_socket_t *s, char *why)
{
    const uint8_t *a = s->address;
    const char *zero = check_counts(s);

    if (a[0] != 127 && !s->remote)
        snprintf(why, INSPECTOR_WHY_MOST, "address %u.%u.%u.%u is not on "
            "the loopback: remote takes it", a[0], a[1], a[2], a[3]);
    else if (zero)
        snprintf(why, INSPECTOR_WHY_MOST, "%s", zero);
    return ((a[0] == 127 || s->remote) && !zero);
}

static bool take_memory(inspector_server_t *v, inspector_t *in,
    const inspector_socket_t *s)
{
    size_t each = 0;

    v->in = in;
    v->connections = s->connections;
    v->requests = s->requests;
    v->write = s->write;
    memcpy(v->address, s->address, sizeof(v->address));
    v->in_most = INSPECTOR_HEAD_MOST + in->bytes;
    v->out_most = SERVE_HEAD_ROOM + in->room;
    each = v->in_most + v->out_most;
    v->slots = calloc(s->connections, sizeof(*v->slots));
    v->rooms = calloc(s->connections, each);
    for (uint32_t i = 0; v->slots && v->rooms && i < s->connections; i++) {
        v->slots[i].in = v->rooms + (size_t)i * each;
        v->slots[i].out = v->slots[i].in + v->in_most;
    }
    return (v->slots && v->rooms);
}

static bool take_socket(inspector_server_t *v, const inspector_socket_t *s)
{
    os_address_t at = { { s->address[0], s->address[1], s->address[2],
        s->address[3] }, s->port, {} };

    v->listener = os_tcp_listen(&at, SERVE_BACKLOG);
    if (!v->listener || os_socket_get_address(v->listener, &at))
        return (false);
    v->port = at.port;
    return (true);
}

inspector_server_t *inspector_listen(inspector_t *in,
    const inspector_socket_t *s, char *why)
{
    inspector_server_t *v = nullptr;
    const uint8_t *a = s->address;

    if (!check_socket(s, why))
        return (nullptr);
    v = calloc(1, sizeof(*v));
    if (!v || !take_memory(v, in, s))
        snprintf(why, INSPECTOR_WHY_MOST, "no memory");
    else if (!take_socket(v, s))
        snprintf(why, INSPECTOR_WHY_MOST, "no socket at %u.%u.%u.%u:%u",
            a[0], a[1], a[2], a[3], s->port);
    else
        return (v);
    inspector_stop(v);
    return (nullptr);
}
