/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "udp.h"

static void receive(udp_pair_t *pair, size_t room_len, bool sent)
{
    char room[16] = "";
    uint32_t peer = UINT32_MAX;
    int64_t got = 0;

    if (sent)
        printf("wait: %d\n", net_udp_wait(pair->u, UDP_WAIT_NANOS));
    got = pair->t.receive(pair->t.ud, &peer, room, room_len);
    printf("receive: %lld, peer %u, skipped %llu\n", (long long)got,
        got > 0 ? peer : UINT32_MAX,
        (unsigned long long)net_udp_get_skipped(pair->u));
}

static bool send_from(udp_pair_t *pair, bool known)
{
    os_socket_t *stranger = known ? nullptr : os_udp_open(&UDP_LOOPBACK);
    os_socket_t *s = known ? pair->other : stranger;
    int64_t sent = s ? os_udp_send(s, &pair->book[0], "datagram", 8) : -1;

    printf("sent: %lld\n", (long long)sent);
    os_socket_close(stranger);
    return (sent > 0);
}

static bool send_many(udp_pair_t *pair, const char *kind)
{
    os_address_t twin[2] = { pair->book[1], pair->book[1] };
    char why[NET_WHY_MOST] = "";
    uint32_t times = strcmp(kind, "flood") ? 1 : UDP_FLOOD;
    int64_t sent = 0;

    twin[0].ip[0] = 10;
    if (!strcmp(kind, "twin") && net_udp_set_book(pair->u, twin, 2, why))
        printf("book: %s\n", why);
    for (uint32_t i = 0; i < times; i++)
        sent = os_udp_send(pair->other, &pair->book[0], "datagram", 8);
    if (times > 1)
        udp_settle(pair);
    printf("sent: %lld\n", (long long)sent);
    return (sent > 0);
}

static void send_to(udp_pair_t *pair, uint32_t peer)
{
    char room[16] = "";
    int64_t sent = pair->t.send(pair->t.ud, peer, "ping", 4);
    int64_t got = 0;

    if (sent > 0 && !os_socket_wait(pair->other, UDP_WAIT_NANOS))
        got = os_udp_receive(pair->other, nullptr, room, sizeof(room));
    printf("send: %lld, got %lld\n", (long long)sent, (long long)got);
}

int udp_talk(const char *kind, udp_pair_t *pair)
{
    bool sent = false;

    if (!strcmp(kind, "known") || !strcmp(kind, "long"))
        sent = send_from(pair, true);
    else if (!strcmp(kind, "stranger"))
        sent = send_from(pair, false);
    else if (!strcmp(kind, "twin") || !strcmp(kind, "flood"))
        sent = send_many(pair, kind);
    if (!strcmp(kind, "send"))
        send_to(pair, 1);
    else if (!strcmp(kind, "nopeer"))
        send_to(pair, 2);
    else
        receive(pair, strcmp(kind, "long") && strcmp(kind, "flood") ? 16 : 4,
            sent);
    return (0);
}
