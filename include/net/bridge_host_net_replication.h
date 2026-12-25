/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_NET_REPLICATION_H
    #define BRIDGE_HOST_NET_REPLICATION_H

    #include "bridge_host_net_chain.h"

constexpr uint32_t NET_FIELDS_MOST = 64;
constexpr uint32_t NET_HELD = UINT32_MAX;
constexpr uint32_t NET_TOO_LARGE = UINT32_MAX - 1;
constexpr uint32_t NET_REPLICA_VERSION = 1;
constexpr uint32_t NET_TYPES_MOST = 16;
constexpr uint32_t NET_BASELINES_MOST = 32;
constexpr uint64_t NET_REPLICA_MEMORY_DEFAULT = 1ULL << 30;
constexpr uint32_t NET_REPLICA_WINDOW_DEFAULT = 1U << 16;

enum net_field_kind : uint8_t {
    NET_FIELD_BYTES = 1,
    NET_FIELD_INT = 2,
    NET_FIELD_FLOAT = 3
};

enum net_blend : uint8_t {
    NET_BLEND_NONE = 0,
    NET_BLEND_LINEAR = 1,
    NET_BLEND_ANGLE = 2,
    NET_BLEND_QUATERNION = 3
};

typedef struct {
    double scale;
    uint32_t offset;
    uint32_t size;
    enum net_field_kind kind;
    uint8_t blend;
    uint8_t pad[6];
} net_field_t;

typedef struct {
    const net_field_t *fields;
    uint32_t count;
    uint32_t size;
} net_layout_t;

typedef struct {
    uint64_t id;
    uint64_t last_sent;
    uint64_t priority;
    uint32_t importance;
    uint32_t bytes;
    uint32_t datagram;
    uint32_t pad;
} net_candidate_t;

typedef struct {
    uint64_t step;
    uint32_t budget;
    uint32_t mtu;
    uint32_t header;
    uint32_t pad;
} net_budget_t;

typedef struct {
    const char *name;
    net_layout_t layout;
} net_type_t;

typedef struct {
    const net_type_t *types;
    uint32_t type_count;
    uint32_t first;
    uint32_t count;
    uint32_t baselines;
    uint32_t mtu;
    uint32_t pad;
} net_replica_config_t;

typedef struct {
    net_replica_config_t replica;
    bool (*relevant)(void *ud, uint32_t client, uint64_t id);
    void *ud;
    uint64_t memory;
    uint32_t clients;
    uint32_t budget;
    uint32_t importance;
    uint32_t tables;
    uint32_t changes;
    uint32_t pad;
} net_server_config_t;

typedef struct {
    net_replica_config_t replica;
    const char *identity;
    uint64_t memory;
    uint64_t start;
    double blend;
    uint32_t server;
    uint32_t input_bytes;
    uint32_t history;
    uint32_t window;
} net_client_config_t;

typedef struct {
    const void *at;
    size_t len;
} net_datagram_t;

typedef struct net_server net_server_t;

typedef struct net_client net_client_t;

[[nodiscard]] int net_quantize(double value, double scale, int64_t *q);

double net_dequantize(int64_t q, double scale);

[[nodiscard]] int net_layout_check(const net_layout_t *l, char *why);

size_t net_delta_most(const net_layout_t *l);

[[nodiscard]] int64_t net_delta_encode(const net_layout_t *l,
    const void *base, const void *now, void *out);

[[nodiscard]] int64_t net_delta_decode(const net_layout_t *l, void *state,
    const void *bytes, size_t len);

[[nodiscard]] int64_t net_schedule(net_candidate_t *c, uint32_t count,
    const net_budget_t *b);

[[nodiscard]] net_server_t *net_server_open(const net_server_config_t *c,
    const net_world_t *w, const net_transport_t *t, char *why);

[[nodiscard]] int net_server_take(net_server_t *s, uint32_t client,
    net_datagram_t d, char *why);

[[nodiscard]] int net_server_step(net_server_t *s, uint64_t step, char *why);

void net_server_get_counts(const net_server_t *s, net_counts_t *c);

void net_server_close(net_server_t *s);

[[nodiscard]] net_client_t *net_client_open(const net_client_config_t *c,
    const net_world_t *w, const net_transport_t *t, char *why);

[[nodiscard]] int net_client_take(net_client_t *c, net_datagram_t d,
    char *why);

[[nodiscard]] int net_client_pump(net_client_t *c);

[[nodiscard]] int net_client_input(net_client_t *c, uint64_t step,
    const void *input);

[[nodiscard]] int net_client_apply(net_client_t *c, net_chain_t *chain,
    uint64_t now, char *why);

void net_client_get_counts(const net_client_t *c, net_counts_t *n);

uint64_t net_client_get_stalls(const net_client_t *c, char *why);

void net_client_close(net_client_t *c);

#endif
