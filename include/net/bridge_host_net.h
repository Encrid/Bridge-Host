/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_NET_H
    #define BRIDGE_HOST_NET_H

    #include <stddef.h>
    #include <stdint.h>

constexpr uint32_t NET_PEERS_MOST = 64;
constexpr uint32_t NET_WHY_MOST = 160;
constexpr uint32_t NET_MTU_MOST = 65'507;
constexpr int NET_WAIT = 1;
constexpr int NET_REFUSED = -1;
constexpr int NET_DESYNC = -2;

enum net_topology : uint8_t {
    NET_MESH = 1,
    NET_RELAY = 2
};

typedef struct {
    int64_t (*send)(void *ud, uint32_t peer, const void *bytes, size_t len);
    int64_t (*receive)(void *ud, uint32_t *peer, void *room, size_t len);
    void *ud;
} net_transport_t;

typedef struct {
    uint32_t peers;
    uint32_t me;
    uint32_t input_bytes;
    uint32_t input_delay;
    uint32_t window;
    uint32_t check_every;
    uint32_t mtu;
    enum net_topology topology;
    uint8_t pad[3];
    uint32_t relay;
} net_lockstep_config_t;

typedef struct {
    uint64_t step;
    uint64_t mine;
    uint64_t theirs;
    uint32_t peer;
    uint32_t pad;
} net_desync_t;

typedef struct {
    uint64_t sent;
    uint64_t received;
    uint64_t dropped;
    uint64_t bytes;
} net_counts_t;

typedef struct net_lockstep net_lockstep_t;

[[nodiscard]] net_lockstep_t *net_lockstep_open(
    const net_lockstep_config_t *c, const net_transport_t *t, char *why);

[[nodiscard]] int net_lockstep_input(net_lockstep_t *l, const void *bytes);

[[nodiscard]] int net_lockstep_pump(net_lockstep_t *l);

[[nodiscard]] int net_lockstep_step(net_lockstep_t *l, uint64_t *step,
    void *inputs);

[[nodiscard]] int net_lockstep_check(net_lockstep_t *l, uint64_t sum);

int net_lockstep_get_desync(const net_lockstep_t *l, net_desync_t *d);

void net_lockstep_get_counts(const net_lockstep_t *l, net_counts_t *c);

void net_lockstep_close(net_lockstep_t *l);

#endif
