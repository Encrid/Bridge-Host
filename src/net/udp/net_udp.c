/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "net_udp.h"

static int64_t send_datagram(void *ud, uint32_t peer, const void *bytes,
    size_t len)
{
    net_udp_t *u = ud;

    if (peer >= u->peers)
        return (-1);
    return (os_udp_send(u->socket, &u->book[peer], bytes, len));
}

static uint32_t find_peer(const net_udp_t *u, const os_address_t *from)
{
    uint32_t i = 0;

    while (i < u->peers && (u->book[i].port != from->port
        || memcmp(u->book[i].ip, from->ip, sizeof(from->ip))))
        i++;
    return (i);
}

static int64_t receive_datagram(void *ud, uint32_t *peer, void *room,
    size_t len)
{
    net_udp_t *u = ud;
    os_address_t from = {};
    int64_t got = 1;

    for (uint32_t i = 0; i < NET_UDP_SKIP_MOST && got > 0; i++) {
        got = os_udp_receive(u->socket, &from, u->datagram, OS_DATAGRAM_MOST);
        *peer = got > 0 ? find_peer(u, &from) : 0;
        if (got > 0 && *peer < u->peers && (size_t)got <= len) {
            memcpy(room, u->datagram, (size_t)got);
            return (got);
        }
        u->skipped += got > 0;
    }
    return (got < 0 ? -1 : 0);
}

net_transport_t net_udp_get_transport(net_udp_t *u)
{
    return ((net_transport_t){ send_datagram, receive_datagram, u });
}

uint64_t net_udp_get_skipped(const net_udp_t *u)
{
    return (u->skipped);
}
