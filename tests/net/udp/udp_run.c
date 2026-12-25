/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "udp.h"

static int open_peers(udp_peer_t *p, uint32_t peers, os_address_t *book)
{
    char why[NET_WHY_MOST] = "";

    for (uint32_t i = 0; i < peers; i++) {
        p[i].me = i;
        p[i].u = net_udp_open(&UDP_LOOPBACK, why);
        if (!p[i].u || net_udp_get_address(p[i].u, &book[i])) {
            printf("open: %s\n", why);
            return (-1);
        }
    }
    return (0);
}

static int start_peers(udp_peer_t *p, const udp_plan_t *plan,
    const os_address_t *book)
{
    net_lockstep_config_t c = { plan->peers, 0, UDP_INPUT, 2, 8,
        UDP_CHECK_EVERY, 1200, plan->topology, {}, 0 };
    char why[NET_WHY_MOST] = "";
    net_transport_t t = {};

    for (uint32_t i = 0; i < plan->peers; i++) {
        c.me = i;
        t = net_udp_get_transport(p[i].u);
        p[i].l = nullptr;
        if (!net_udp_set_book(p[i].u, book, plan->peers, why))
            p[i].l = net_lockstep_open(&c, &t, why);
        if (!p[i].l) {
            printf("start: %s\n", why);
            return (-1);
        }
    }
    return (0);
}

static void run_rounds(udp_peer_t *p, const udp_plan_t *plan)
{
    uint32_t busy = 1;

    for (uint32_t round = 0; round < UDP_ROUNDS && busy; round++) {
        busy = 0;
        for (uint32_t i = 0; i < plan->peers; i++)
            busy += udp_turn(&p[i], plan);
    }
}

static void print_peer(const udp_peer_t *p, const udp_plan_t *plan)
{
    bool agree = true;

    for (uint32_t i = 0; i < plan->peers; i++) {
        printf("peer %u: ran %u\n", i, p[i].ran);
        agree = agree && p[i].hash == p[0].hash;
    }
    printf("agree: %s\n", agree ? "yes" : "no");
    printf("sum: %llu\n", (unsigned long long)p[0].hash);
}

int udp_run(const udp_plan_t *plan)
{
    udp_peer_t *p = calloc(plan->peers, sizeof(*p));
    os_address_t book[NET_PEERS_MOST] = {};
    int result = p ? open_peers(p, plan->peers, book) : -1;

    if (!result)
        result = start_peers(p, plan, book);
    if (!result) {
        run_rounds(p, plan);
        print_peer(p, plan);
    }
    for (uint32_t i = 0; p && i < plan->peers; i++) {
        net_lockstep_close(p[i].l);
        net_udp_close(p[i].u);
    }
    free(p);
    return (result != 0);
}
