/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "net_udp.h"

net_udp_t *net_udp_open(const os_address_t *at, char *why)
{
    net_udp_t *u = calloc(1, sizeof(*u));

    if (u)
        u->datagram = malloc(OS_DATAGRAM_MOST);
    if (u && u->datagram)
        u->socket = os_udp_open(at);
    if (u && u->socket)
        return (u);
    if (u && u->datagram)
        snprintf(why, NET_WHY_MOST, "no socket at port %u", at->port);
    else
        snprintf(why, NET_WHY_MOST, "no memory for %s", u ? "the datagram"
            : "the transport");
    net_udp_close(u);
    return (nullptr);
}

int net_udp_get_address(const net_udp_t *u, os_address_t *at)
{
    return (os_socket_get_address(u->socket, at));
}

int net_udp_set_book(net_udp_t *u, const os_address_t *book, uint32_t peers,
    char *why)
{
    if (peers < 2 || peers > NET_PEERS_MOST) {
        snprintf(why, NET_WHY_MOST, "peers is %u: from 2 to %u", peers,
            NET_PEERS_MOST);
        return (-1);
    }
    memcpy(u->book, book, (size_t)peers * sizeof(*book));
    u->peers = peers;
    return (0);
}

int net_udp_wait(net_udp_t *u, uint64_t nanos)
{
    return (os_socket_wait(u->socket, nanos));
}

void net_udp_close(net_udp_t *u)
{
    if (!u)
        return;
    os_socket_close(u->socket);
    free(u->datagram);
    free(u);
}
