/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "udp.h"

static int open_some(bool busy)
{
    char why[NET_WHY_MOST] = "";
    net_udp_t *a = net_udp_open(&UDP_LOOPBACK, why);
    os_address_t at = {};
    net_udp_t *b = nullptr;
    net_udp_t *shown = a;

    if (a && busy && !net_udp_get_address(a, &at))
        b = net_udp_open(&at, why);
    if (busy)
        shown = b;
    printf("open: %s\n", shown ? "taken" : why);
    net_udp_close(b);
    net_udp_close(a);
    return (0);
}

static int set_book(const char *word)
{
    char why[NET_WHY_MOST] = "";
    net_udp_t *u = net_udp_open(&UDP_LOOPBACK, why);
    os_address_t book[NET_PEERS_MOST + 1] = {};
    uint32_t peers = (uint32_t)strtoul(word, nullptr, 10);

    if (!u)
        printf("open: %s\n", why);
    else if (net_udp_set_book(u, book, peers, why))
        printf("book: %s\n", why);
    else
        printf("book: taken\n");
    net_udp_close(u);
    return (0);
}

static int open_pair(udp_pair_t *pair)
{
    char why[NET_WHY_MOST] = "";

    pair->u = net_udp_open(&UDP_LOOPBACK, why);
    pair->other = os_udp_open(&UDP_LOOPBACK);
    if (!pair->u || !pair->other
        || net_udp_get_address(pair->u, &pair->book[0])
        || os_socket_get_address(pair->other, &pair->book[1])
        || net_udp_set_book(pair->u, pair->book, 2, why)) {
        printf("pair: %s\n", why[0] ? why : "refused");
        return (-1);
    }
    pair->t = net_udp_get_transport(pair->u);
    return (0);
}

int udp_alone(int count, char **words)
{
    udp_pair_t pair = {};
    int result = 0;

    if (!strcmp(words[1], "open") || !strcmp(words[1], "busy"))
        return (open_some(!strcmp(words[1], "busy")));
    if (!strcmp(words[1], "book"))
        return (count == 3 ? set_book(words[2]) : 2);
    if (!open_pair(&pair))
        result = udp_talk(words[1], &pair);
    os_socket_close(pair.other);
    net_udp_close(pair.u);
    return (result);
}
