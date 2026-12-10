/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef LOCKSTEP_H
    #define LOCKSTEP_H

    #include "bridge_host_net.h"

enum lockstep_stream : uint32_t {
    LOCKSTEP_INPUTS = 0,
    LOCKSTEP_SUMS = 1,
    LOCKSTEP_STREAMS = 2
};

constexpr uint8_t LOCKSTEP_MAGIC[2] = { 'B', 'H' };
constexpr uint8_t LOCKSTEP_VERSION = 1;
constexpr uint8_t LOCKSTEP_KIND = 1;
constexpr uint32_t LOCKSTEP_HEAD = 8;
constexpr uint32_t LOCKSTEP_ACK = 8;
constexpr uint32_t LOCKSTEP_BLOCKS = 2;
constexpr uint32_t LOCKSTEP_BLOCK = 10;
constexpr uint32_t LOCKSTEP_SUM = 8;
constexpr uint32_t LOCKSTEP_RECEIVE_MOST = 256;

typedef struct {
    uint8_t *records;
    uint32_t have;
    uint32_t size;
    uint32_t slots;
    uint32_t pad;
} lockstep_stream_t;

typedef struct {
    const uint8_t *bytes;
    size_t len;
    size_t at;
    uint32_t from;
    bool apply;
} lockstep_cursor_t;

struct net_lockstep {
    net_lockstep_config_t c;
    net_transport_t t;
    uint32_t ran;
    uint32_t rounds;
    bool desynced;
    net_desync_t desync;
    net_counts_t counts;
    lockstep_stream_t *streams;
    uint32_t *acked;
    uint8_t *datagram;
};

lockstep_stream_t *lockstep_get_stream(const net_lockstep_t *l,
    uint32_t origin, uint32_t stream);

uint32_t *lockstep_get_acked(const net_lockstep_t *l, uint32_t dest,
    uint32_t origin, uint32_t stream);

bool lockstep_is_forwarded(const net_lockstep_config_t *c, uint32_t sender,
    uint32_t origin, uint32_t receiver);

bool lockstep_is_talking(const net_lockstep_config_t *c, uint32_t peer);

uint32_t lockstep_get_low(const net_lockstep_t *l, uint32_t origin,
    uint32_t stream);

bool lockstep_put_record(net_lockstep_t *l, uint32_t origin, uint32_t stream,
    const uint8_t *record);

void lockstep_compare(net_lockstep_t *l, uint32_t origin, uint32_t k);

bool lockstep_check_config(const net_lockstep_config_t *c, char *why);

int lockstep_send(net_lockstep_t *l, uint32_t dest);

void lockstep_receive(net_lockstep_t *l, uint32_t from, const uint8_t *bytes,
    size_t len);

bool lockstep_read_block(net_lockstep_t *l, lockstep_cursor_t *r);

uint32_t lockstep_count_acks(const net_lockstep_config_t *c, uint32_t sender,
    uint32_t receiver);

void wire_put_u16(uint8_t *at, uint16_t value);

void wire_put_u32(uint8_t *at, uint32_t value);

void wire_put_u64(uint8_t *at, uint64_t value);

uint32_t wire_get(const uint8_t *at, uint32_t bytes);

uint64_t wire_get_u64(const uint8_t *at);

#endif
