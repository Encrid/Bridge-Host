/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef REPLICA_H
    #define REPLICA_H

    #include "replication.h"

typedef unsigned __int128 wide_t;

constexpr uint8_t KIND_STATES = 1;
constexpr uint8_t KIND_ACKS = 2;
constexpr uint8_t ENTRY_STATE = 1;
constexpr uint8_t ENTRY_GONE = 2;
constexpr size_t STATE_HEADER = 12;
constexpr size_t ACK_HEADER = 4;
constexpr size_t ACK_ENTRY = 16;
constexpr size_t GONE_ENTRY = 9;
constexpr uint32_t RECEIVE_MOST = 256;

typedef struct {
    net_layout_t layout;
    uint32_t index;
    uint32_t at;
} kind_t;

typedef struct {
    net_world_t w;
    net_transport_t t;
    net_field_t fields[NET_TYPES_MOST][NET_FIELDS_MOST];
    kind_t kinds[NET_TYPES_MOST];
    uint8_t *zeros;
    uint8_t *datagram;
    uint8_t *scratch;
    uint8_t *entry;
    uint32_t types;
    uint32_t first;
    uint32_t count;
    uint32_t baselines;
    uint32_t mtu;
    uint32_t record;
    uint64_t entry_most;
    uint64_t memory;
} shape_t;

typedef struct {
    uint64_t id;
    uint64_t seen;
    uint64_t changed;
} spot_t;

typedef struct {
    uint64_t held;
    uint64_t acked;
    uint64_t last;
    uint64_t left;
    uint32_t newer;
    uint32_t next;
} seat_t;

constexpr uint8_t SHOWN_NONE = 0;
constexpr uint8_t SHOWN_MOVING = 1;
constexpr uint8_t SHOWN_SETTLED = 2;

typedef struct {
    uint64_t id;
    uint64_t newest;
    uint64_t world;
    uint32_t next;
    bool alive;
    bool dirty;
    bool ack;
    uint8_t shown;
} place_t;

typedef struct {
    reader_t r;
    uint64_t step;
    uint64_t id;
    char *why;
    uint32_t entry;
    uint32_t slot;
    bool apply;
    bool stale;
    bool kept;
    uint8_t pad[5];
} take_t;

typedef struct {
    net_column_t cols[NET_TYPES_MOST];
    char *why;
    bool changed;
    uint8_t pad[7];
} rows_t;

struct net_server {
    shape_t s;
    net_server_config_t c;
    net_counts_t counts;
    spot_t *spots;
    uint8_t *now;
    seat_t *seats;
    uint8_t *base;
    uint8_t *rings;
    net_candidate_t *candidates;
    net_table_t *tables;
    net_changed_t *changes;
    uint64_t tick;
    uint64_t step;
    bool read;
    uint8_t pad[7];
};

struct net_client {
    shape_t s;
    net_counts_t counts;
    char *identity;
    place_t *places;
    place_t *saved;
    uint8_t *rings;
    net_edit_t *edits;
    uint64_t *ids;
    uint8_t *inputs;
    uint64_t *input_steps;
    uint64_t *marks;
    uint8_t *blended;
    double blend;
    uint64_t checks;
    uint64_t stalls;
    uint64_t late;
    uint64_t taken;
    uint64_t top;
    uint64_t at;
    uint32_t server;
    uint32_t input_bytes;
    uint32_t history;
    uint32_t window;
    bool chained;
    uint8_t pad[7];
};

[[nodiscard]] bool shape_open(shape_t *s, const net_replica_config_t *c,
    const net_world_t *w, char *why);

[[nodiscard]] bool shape_types(shape_t *s, const net_replica_config_t *c,
    char *why);

[[nodiscard]] bool shape_budget(const shape_t *s, uint32_t budget, char *why);

[[nodiscard]] bool shape_bound(wide_t bytes, const shape_t *s,
    uint32_t clients, char *why);

[[nodiscard]] bool shape_room(shape_t *s, char *why);

void shape_close(shape_t *s);

uint8_t *shape_kept(const shape_t *s, uint8_t *ring, uint32_t k);

[[nodiscard]] bool shape_slot(const shape_t *s, uint64_t id, uint32_t *slot);

[[nodiscard]] bool ring_find(const shape_t *s, uint8_t *ring, uint64_t step,
    uint32_t *k);

uint8_t *ring_push(const shape_t *s, uint8_t *ring, uint32_t *next,
    uint64_t step);

void ring_clear(const shape_t *s, uint8_t *ring, uint32_t *next);

uint32_t ring_newer(const shape_t *s, uint8_t *ring, uint64_t step);

void put_u64(uint8_t *at, uint64_t value);

uint64_t get_u64(const uint8_t *at);

void put_u16(uint8_t *at, uint16_t value);

uint16_t get_u16(const uint8_t *at);

seat_t *server_seat(const net_server_t *s, uint32_t client, uint32_t slot);

uint8_t *server_ring(const net_server_t *s, uint32_t client, uint32_t slot);

[[nodiscard]] int64_t server_entry(const net_server_t *s, uint32_t client,
    uint32_t slot, uint8_t *out);

[[nodiscard]] int server_read(net_server_t *s, char *why);

[[nodiscard]] int server_rows(net_server_t *s, const net_table_t *t,
    bool changed, char *why);

[[nodiscard]] int64_t server_pick(net_server_t *s, uint32_t client,
    char *why);

[[nodiscard]] int server_send(net_server_t *s, uint32_t client, uint32_t n);

[[gnu::format(printf, 2, 3)]] bool replica_say(char *why, const char *fault,
    ...);

[[nodiscard]] bool replica_room(char *why, const void *const *held,
    const bool *skip, const char *const *names);

[[gnu::format(printf, 2, 3)]] int replica_fail(char *why, const char *fault,
    ...);

[[gnu::format(printf, 2, 3)]] int client_refuse(take_t *k, const char *fault,
    ...);

[[nodiscard]] int client_entry(net_client_t *c, take_t *k);

[[nodiscard]] int client_state(net_client_t *c, take_t *k);

[[nodiscard]] int client_skip(net_client_t *c, take_t *k);

[[nodiscard]] int client_varints(const net_client_t *c, take_t *k,
    uint64_t *base, uint64_t *mask);

uint8_t *client_ring(const net_client_t *c, uint32_t slot);

[[nodiscard]] int client_write(net_client_t *c, char *why);

[[nodiscard]] bool client_check_blend(const net_client_config_t *c,
    char *why);

[[nodiscard]] bool client_shape(net_client_t *n, const net_client_config_t *c,
    const net_world_t *w, char *why);

double replica_get_float(const net_field_t *f, const uint8_t *at);

bool replica_put_float(const net_field_t *f, uint8_t *at, double value);

bool replica_blend_layout(const net_layout_t *l, uint8_t *out,
    const uint8_t *newest, double blend);

bool replica_blend_settled(const net_layout_t *l, const uint8_t *out,
    const uint8_t *newest);

bool replica_blend_step(const net_layout_t *l, uint8_t *out,
    const uint8_t *newest, double blend);

const uint8_t *client_blend(net_client_t *c, uint32_t i);

void client_blend_keep(net_client_t *c, uint32_t i);

uint32_t client_moving(net_client_t *c);

#endif
