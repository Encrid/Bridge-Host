/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_BRIDGE_H
    #define TEST_NET_BRIDGE_H

    #include "bridge.h"
    #include "bridge_abi.h"
    #include "bridge_host_net_chain.h"

constexpr uint32_t NB_PATH = 512;
constexpr char NB_MODULE[] = "net:ngrow@1.0.0";

typedef struct {
    bridge_world_t *w;
    const char *backend;
    const char *copies;
    char module[NB_PATH];
    bridge_backend_t backends[1];
    bridge_setting_t settings[1];
    const char *phases[1];
} nb_t;

bool nb_open(nb_t *nb, bool load);

int nb_load(void *ud);

net_world_t nb_world(nb_t *nb);

net_world_t nb_calls(void);

void nb_join(const nb_t *nb, const net_chain_t *c, uint64_t step);

void nb_apply(nb_t *nb, const net_chain_t *c, uint64_t step);

void nb_sum(nb_t *nb, const net_chain_t *c, uint64_t step);

void nb_link(const net_chain_t *c, uint64_t step);

void nb_flip(nb_t *nb, const net_chain_t *c, uint64_t step, uint64_t at);

#endif
