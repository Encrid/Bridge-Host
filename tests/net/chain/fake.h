/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_CHAIN_FAKE_H
    #define TEST_NET_CHAIN_FAKE_H

    #include "bridge_host_net_chain.h"

enum fake_fault : uint8_t {
    FAKE_NONE = 0,
    FAKE_TICK,
    FAKE_SIZE,
    FAKE_TAKE,
    FAKE_SUM,
    FAKE_APPLY,
    FAKE_LATE,
    FAKE_SEED,
    FAKE_LOAD,
    FAKE_NO_CALL,
    FAKE_NO_JOIN
};

typedef struct {
    uint64_t full;
    uint64_t tick;
    uint64_t state;
} fake_image_t;

typedef struct {
    uint64_t state;
    int64_t tick;
    uint32_t takes;
    uint32_t applies;
    uint32_t since;
    enum fake_fault fault;
    uint8_t pad[3];
} fake_t;

net_world_t fake_calls(void);

net_world_t fake_world(fake_t *f);

#endif
