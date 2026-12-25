/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef ROOMS_H
    #define ROOMS_H

    #include <stdlib.h>

    #include "bridge_host_net_replication.h"

constexpr uint32_t ROOMS_SEEDS = 4096;
constexpr uint32_t ROOMS_TRIALS = 64;
constexpr uint32_t ROOMS_TRIES = 64;
constexpr uint32_t ROOMS_TYPES = 16;
constexpr uint32_t ROOMS_SIZE = 64;
constexpr uint64_t ROOMS_REAL = 1U << 16;

typedef struct {
    uint64_t seeds[ROOMS_SEEDS];
    uint64_t asked;
    uint32_t count;
    uint32_t reach[2];
    uint32_t pad;
} rooms_t;

typedef struct {
    const char *name;
    const char *(*check)(uint64_t x, bool mutant);
    const char *mutant;
    const char *reach[2];
} rooms_rule_t;

typedef struct {
    char names[ROOMS_TYPES][ROOMS_SIZE + 1];
    net_field_t fields[ROOMS_TYPES];
    net_type_t types[ROOMS_TYPES];
    net_server_config_t server;
    net_client_config_t client;
    bool serves;
    uint8_t pad[7];
} drawn_t;

rooms_t *rooms_get(void);

uint64_t rooms_next(uint64_t *x);

net_lockstep_config_t rooms_draw(uint64_t *x, bool wide);

net_transport_t rooms_transport(void);

net_world_t rooms_world(void);

void *rooms_calloc(size_t count, size_t size);

void *rooms_malloc(size_t bytes);

void rooms_draw_replicas(uint64_t *x, drawn_t *d);

bool rooms_open(drawn_t *d, uint64_t memory, char *why);

bool rooms_fits(const net_replica_config_t *c);

const char *rooms_edits(uint64_t x, bool mutant);

const char *rooms_replicas(uint64_t x, bool mutant);

const char *rooms_streams(uint64_t x, bool mutant);

const char *rooms_window(uint64_t x, bool mutant);

#endif
