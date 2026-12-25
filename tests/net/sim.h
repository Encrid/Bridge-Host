/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef SIM_H
    #define SIM_H

    #include "mailbox.h"

constexpr uint32_t SIM_INPUT = 4;
constexpr uint32_t SIM_CHECK_EVERY = 4;
constexpr uint32_t SIM_ROUNDS = 20'000;

typedef struct {
    uint32_t peers;
    uint32_t delay;
    uint32_t steps;
    uint32_t drop;
    uint32_t bad_peer;
    uint32_t bad_step;
    uint32_t mtu;
    enum net_topology topology;
    uint8_t pad[3];
} sim_plan_t;

typedef struct {
    net_lockstep_t *l;
    mailbox_end_t end;
    uint32_t given;
    uint32_t ran;
    uint64_t hash;
    uint64_t seen;
    bool check_due;
    bool stopped;
    uint8_t pad[6];
} sim_peer_t;

typedef struct {
    const char *kind;
    uint32_t at;
    uint8_t value;
    uint8_t from;
    uint16_t copies;
    int32_t len;
    uint32_t broken;
} datagram_change_t;

int sim_run(const sim_plan_t *plan);

bool sim_turn(sim_peer_t *p, const sim_plan_t *plan);

int datagram_run(const char *kind);

#endif
