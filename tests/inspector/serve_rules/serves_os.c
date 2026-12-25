/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "serves.h"

os_socket_t *os_tcp_listen(const os_address_t *, uint32_t)
{
    return (&serves_get()->listener);
}

int os_socket_get_address(const os_socket_t *, os_address_t *at)
{
    at->port = 1;
    return (0);
}

int os_tcp_accept(os_socket_t *, os_socket_t **taken)
{
    serves_t *g = serves_get();

    for (uint32_t i = 0; i < g->clients; i++)
        if (!g->client[i].taken) {
            g->client[i].taken = true;
            *taken = &g->client[i];
            return (0);
        }
    *taken = nullptr;
    return (1);
}

int64_t os_tcp_read(os_socket_t *s, void *room, size_t len)
{
    size_t n = s->len - s->read;

    if (!n)
        return (s->ends ? -1 : 0);
    n = serves_pick((uint32_t)n + 1);
    n = n < len ? n : len;
    memcpy(room, s->ask + s->read, n);
    s->read += n;
    return ((int64_t)n);
}

int64_t os_tcp_write(os_socket_t *s, const void *bytes, size_t len)
{
    const size_t n = serves_pick((uint32_t)len + 1);

    serves_get()->answers += !s->answered;
    s->answered = true;
    if (s->written + n < sizeof(s->got))
        memcpy(s->got + s->written, bytes, n);
    s->written += n;
    return ((int64_t)n);
}
