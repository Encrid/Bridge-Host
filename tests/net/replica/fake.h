/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_REPLICA_FAKE_H
    #define TEST_NET_REPLICA_FAKE_H

    #include "bridge_host_net_replication.h"

constexpr uint32_t FAKE_MOST = 1024;
constexpr uint32_t FAKE_TABLES = 3;
constexpr char FAKE_MODULE[] = "game:net@1.0.0";

typedef struct {
    int32_t hp;
    float x;
} body_t;

typedef struct {
    uint64_t id;
    body_t body;
    uint32_t mark;
    uint32_t table;
} fake_entity_t;

typedef struct {
    fake_entity_t e[FAKE_MOST];
    uint32_t stamp[FAKE_TABLES];
    uint32_t tick;
    uint32_t n;
} fake_state_t;

typedef struct {
    fake_state_t s;
    uint64_t ids[FAKE_TABLES][FAKE_MOST];
    body_t bodies[FAKE_TABLES][FAKE_MOST];
    uint32_t marks[FAKE_TABLES][FAKE_MOST];
    uint32_t fault;
    uint32_t pad;
} fake_t;

net_world_t fake_world(fake_t *f);

fake_entity_t *fake_find(fake_t *f, uint64_t id);

fake_entity_t *fake_at(fake_t *f, uint32_t index);

void fake_touch(fake_t *f, uint32_t table);

uint64_t fake_hash(const void *at, size_t len, uint64_t h);

int fake_spawn_at(void *ud, const uint64_t *ids, uint32_t count);

int fake_write(void *ud, const char *identity, const net_edit_t *edits,
    uint32_t count);

int fake_run(void *ud, uint64_t step, const void *input);

int64_t fake_take_image(void *ud, void *at, uint64_t len);

int64_t fake_take_delta(void *ud, uint32_t since, void *at, uint64_t len);

int fake_apply(void *ud, const void *at, uint64_t len);

int fake_checksum(void *ud, uint64_t *out);

int64_t fake_read_tick(void *ud);

#endif
