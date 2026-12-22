/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef UDP_H
    #define UDP_H

    #include "bridge_host_net_udp.h"

constexpr uint32_t UDP_INPUT = 4;
constexpr uint32_t UDP_CHECK_EVERY = 4;
constexpr uint32_t UDP_ROUNDS = 200'000;
constexpr uint64_t UDP_WAIT_NANOS = 3 * OS_SECOND;

constexpr uint32_t UDP_FLOOD = 65;

constexpr os_address_t UDP_LOOPBACK = { .ip = {127, 0, 0, 1} };

typedef struct {
    uint32_t peers;
    uint32_t steps;
    enum net_topology topology;
    uint8_t pad[3];
} udp_plan_t;

typedef struct {
    net_udp_t *u;
    net_lockstep_t *l;
    uint64_t hash;
    uint32_t me;
    uint32_t given;
    uint32_t ran;
    bool check_due;
    bool stopped;
    uint8_t pad[2];
} udp_peer_t;

typedef struct {
    net_udp_t *u;
    os_socket_t *other;
    net_transport_t t;
    os_address_t book[2];
} udp_pair_t;

int udp_run(const udp_plan_t *plan);

bool udp_turn(udp_peer_t *p, const udp_plan_t *plan);

int udp_alone(int count, char **words);

int udp_talk(const char *kind, udp_pair_t *pair);

void udp_settle(udp_pair_t *pair);

#endif
