/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "udp.h"

void udp_settle(udp_pair_t *pair)
{
    os_socket_t *probe = os_udp_open(&UDP_LOOPBACK);
    os_address_t at = {};
    char room[8] = "";
    int64_t got = 0;

    if (probe && !os_socket_get_address(probe, &at)
        && os_udp_send(pair->other, &at, "probe", 5) > 0
        && !os_socket_wait(probe, UDP_WAIT_NANOS))
        got = os_udp_receive(probe, nullptr, room, sizeof(room));
    if (got != 5)
        printf("settle: no probe\n");
    os_socket_close(probe);
}
