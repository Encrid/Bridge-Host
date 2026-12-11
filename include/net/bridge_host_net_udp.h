/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_NET_UDP_H
    #define BRIDGE_HOST_NET_UDP_H

    #include "bridge_host_net.h"
    #include "os.h"

typedef struct net_udp net_udp_t;

[[nodiscard]] net_udp_t *net_udp_open(const os_address_t *at, char *why);

[[nodiscard]] int net_udp_get_address(const net_udp_t *u, os_address_t *at);

[[nodiscard]] int net_udp_set_book(net_udp_t *u, const os_address_t *book,
    uint32_t peers, char *why);

[[nodiscard]] int net_udp_wait(net_udp_t *u, uint64_t nanos);

net_transport_t net_udp_get_transport(net_udp_t *u);

uint64_t net_udp_get_skipped(const net_udp_t *u);

void net_udp_close(net_udp_t *u);

#endif
