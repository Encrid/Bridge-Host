/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef NET_UDP_H
    #define NET_UDP_H

    #include "bridge_host_net_udp.h"

constexpr uint32_t NET_UDP_SKIP_MOST = 64;

struct net_udp {
    os_socket_t *socket;
    uint8_t *datagram;
    uint64_t skipped;
    uint32_t peers;
    uint32_t pad;
    os_address_t book[NET_PEERS_MOST];
};

#endif
