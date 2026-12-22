/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_REPLICA_RIG_H
    #define TEST_NET_REPLICA_RIG_H

    #include "fake.h"

constexpr uint32_t PIPE_MOST = 512;
constexpr uint32_t PIPE_BYTES = 4096;
constexpr uint32_t RIG_CLIENTS = 4;
constexpr uint32_t RIG_LOG = 64;
constexpr uint32_t RIG_HIDDEN = 64;
constexpr uint32_t RIG_INDICES = 4096;
constexpr uint32_t PIPE_SERVER = UINT32_MAX;
constexpr uint32_t RIG_ARG = 8192;
constexpr uint32_t FUZZ_KINDS = 7;

enum fuzz_kind : uint32_t {
    FUZZ_RANDOM = 0,
    FUZZ_CUT = 1,
    FUZZ_FLIP = 2,
    FUZZ_KIND = 3,
    FUZZ_COUNT = 4,
    FUZZ_INDEX = 5,
    FUZZ_STEP = 6
};

enum fuzz_verdict : uint32_t {
    FUZZ_TAKEN = 0,
    FUZZ_REFUSED = 1,
    FUZZ_MUTE = 2,
    FUZZ_CHANGED = 3,
    FUZZ_SHUT = 4
};

typedef struct {
    uint8_t bytes[PIPE_BYTES];
    size_t len;
    uint32_t from;
    uint32_t to;
} packet_t;

typedef struct {
    packet_t q[PIPE_MOST];
    packet_t log[RIG_LOG];
    packet_t ack;
    uint32_t n;
    uint32_t logged;
    uint32_t lose;
    uint32_t lose_acks;
    uint32_t fail;
    uint32_t pad;
} pipe_t;

typedef struct {
    pipe_t *p;
    uint32_t me;
    uint32_t pad;
} end_t;

typedef struct {
    pipe_t pipe;
    end_t ends[RIG_CLIENTS + 1];
    fake_t world;
    fake_t worlds[RIG_CLIENTS];
    net_server_t *server;
    net_client_t *clients[RIG_CLIENTS];
    net_chain_t *chains[RIG_CLIENTS];
    net_field_t fields[3];
    net_type_t types[2];
    net_server_config_t sc;
    net_client_config_t cc;
    net_chain_config_t chain;
    uint64_t hidden[RIG_HIDDEN];
    uint32_t gens[RIG_INDICES];
    uint64_t step;
    uint64_t now;
    uint64_t memory;
    uint64_t cmemory;
    uint32_t nhidden;
    uint32_t nocall;
    uint32_t norel;
    uint32_t start;
    uint32_t bytes;
    uint32_t spoil;
    uint32_t wide;
    uint32_t marks;
    uint32_t rot;
    uint32_t mute;
} rig_t;

typedef struct {
    uint8_t bytes[PIPE_BYTES];
    size_t len;
    uint64_t x;
    uint32_t seed;
    enum fuzz_kind kind;
} fuzz_t;

net_transport_t pipe_end(end_t *e);

void rig_defaults(rig_t *r);

bool rig_set(rig_t *r, const char *word);

bool rig_open(rig_t *r);

double rig_read_float(const void *at, size_t size);

int rig_mix(const char *arg);

constexpr uint32_t RIG_FAULT_MOST = 160;
constexpr uint32_t RULE_ANGLE = 1;
constexpr uint32_t RULE_CHAIN = 2;
constexpr uint32_t RULE_SHORT = 4;
constexpr uint32_t RULE_EACH = 8;
constexpr uint32_t RULE_QUAT = 16;
constexpr uint32_t RULE_FLOAT = 32;
constexpr uint32_t RULE_ANY = 64;
constexpr uint32_t RIG_NAIVE = 8;

uint64_t rig_next(uint64_t *s);

bool rig_rule_seed(uint64_t seed, uint32_t mode, char *fault);

bool rig_quat_seed(uint64_t seed, uint32_t mode, char *fault);

void rig_frames(const net_layout_t *l, uint8_t *shown,
    const uint8_t *newest, uint64_t count);

bool rig_float_seed(uint64_t seed, uint32_t mode, char *fault);

int rig_direct(const char *word);

void rig_close(rig_t *r);

bool rig_op(rig_t *r, const char *word);

bool rig_client_op(rig_t *r, const char *word);

bool rig_show_op(rig_t *r, const char *op, const char *arg);

void rig_world(rig_t *r, uint32_t client);

void rig_world_all(rig_t *r, const char *arg);

void rig_hide(rig_t *r, bool on, uint32_t client, uint32_t index);

void rig_step(rig_t *r, bool again);

void rig_replay(const rig_t *r, net_client_t *c);

uint64_t rig_client_print(const net_client_t *c, const fake_t *w);

bool rig_spawns(rig_t *r, uint32_t first, const char *count);

uint64_t rig_server_print(const net_server_t *s);

void rig_counts(const rig_t *r);

void rig_forge(rig_t *r, bool acks);

void rig_take(rig_t *r, const char *arg, bool acks);

void rig_inject(rig_t *r, const char *arg);

void rig_flood(rig_t *r, uint32_t to, uint32_t n);

uint8_t rig_forge_value(const uint8_t *values, uint32_t count, uint32_t v,
    uint8_t was);

size_t rig_hex(const char *hex, uint8_t *out, size_t most);

bool rig_set_ref(rig_t *r, const char *word);

void rig_fuzz(rig_t *r, bool acks, const char *arg);

uint64_t fuzz_next(uint64_t *x);

void fuzz_corrupt(const rig_t *r, fuzz_t *z, const packet_t *p, bool acks);

void fuzz_field(const rig_t *r, fuzz_t *z, bool acks);

enum fuzz_verdict fuzz_try(rig_t *r, const fuzz_t *z, bool acks);

uint8_t *fuzz_hold(net_server_t *s);

void fuzz_restore(net_server_t *s, uint8_t *kept);

void rig_ref(rig_t *r, bool show, const char *arg);

#endif
