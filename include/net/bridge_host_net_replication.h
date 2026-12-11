/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_NET_REPLICATION_H
    #define BRIDGE_HOST_NET_REPLICATION_H

    #include "bridge_host_net.h"

constexpr uint32_t NET_FIELDS_MOST = 64;
constexpr uint32_t NET_HELD = UINT32_MAX;
constexpr uint32_t NET_TOO_LARGE = UINT32_MAX - 1;

enum net_field_kind : uint8_t {
    NET_FIELD_BYTES = 1,
    NET_FIELD_INT = 2,
    NET_FIELD_FLOAT = 3
};

typedef struct {
    double scale;
    uint32_t offset;
    uint32_t size;
    enum net_field_kind kind;
    uint8_t pad[7];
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

#endif
