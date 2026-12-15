/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_NET_CHAIN_H
    #define BRIDGE_HOST_NET_CHAIN_H

    #include "bridge_host_net.h"

constexpr uint32_t NET_HISTORY_MOST = 4096;

typedef struct {
    int64_t (*read_tick)(void *ud);
    int64_t (*take_image)(void *ud, void *at, uint64_t len);
    int64_t (*take_delta)(void *ud, uint32_t since, void *at, uint64_t len);
    int (*checksum)(void *ud, uint64_t *out);
    int (*apply)(void *ud, const void *at, uint64_t len);
    int (*seed)(void *ud, const void *at, uint64_t len);
    int (*load)(void *ud);
    void *ud;
} net_world_t;

typedef struct {
    uint32_t keyframe;
    uint32_t history;
} net_chain_config_t;

typedef struct {
    const void *at;
    uint64_t bytes;
    uint64_t step;
    uint64_t sum;
    uint32_t tick;
    bool full;
    uint8_t pad[3];
} net_link_t;

typedef struct net_chain net_chain_t;

[[nodiscard]] net_chain_t *net_chain_open(const net_chain_config_t *c,
    const net_world_t *w, char *why);

[[nodiscard]] int net_chain_keep(net_chain_t *c, uint64_t step);

[[nodiscard]] int net_chain_restore(net_chain_t *c, uint64_t step);

[[nodiscard]] int net_chain_get_link(const net_chain_t *c, uint64_t step,
    net_link_t *link);

void net_chain_close(net_chain_t *c);

[[nodiscard]] int net_join(const net_world_t *w, const void *at,
    uint64_t len, char *why);

#endif
