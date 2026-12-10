/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef REPLICATION_H
    #define REPLICATION_H

    #include "bridge_host_net_replication.h"

static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);

constexpr uint32_t VARINT_MOST = 10;

typedef struct {
    const uint8_t *at;
    size_t len;
    size_t used;
} reader_t;

typedef struct {
    uint64_t spent;
    uint32_t room;
    uint32_t datagrams;
} fill_t;

size_t varint_put(uint8_t *at, uint64_t value);

bool varint_get(reader_t *r, uint64_t *value);

uint64_t zigzag(int64_t value);

int64_t unzigzag(uint64_t value);

bool field_code(const net_field_t *f, const uint8_t *state, uint64_t *code);

uint64_t field_wrap(const net_field_t *f, uint64_t delta);

bool field_fits(const net_field_t *f, uint64_t code);

void field_store(const net_field_t *f, uint8_t *state, uint64_t code);

#endif
