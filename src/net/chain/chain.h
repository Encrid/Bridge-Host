/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef NET_CHAIN_H
    #define NET_CHAIN_H

    #include "bridge_host_net_chain.h"

typedef struct {
    net_link_t link;
    void *room;
    uint64_t size;
} chain_slot_t;

struct net_chain {
    net_world_t w;
    chain_slot_t *slots;
    uint32_t keyframe;
    uint32_t history;
    uint64_t first;
    uint64_t count;
};

[[nodiscard]] chain_slot_t *chain_get_slot(const net_chain_t *c,
    uint64_t step);

[[nodiscard]] bool chain_holds(const net_chain_t *c, uint64_t step);

#endif
