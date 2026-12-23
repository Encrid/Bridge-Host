/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef RULES_H
    #define RULES_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge_host_net_replication.h"

constexpr uint32_t RULES_SEEDS_MOST = 4096;
constexpr uint32_t RULES_STATE_MOST = 1024;
constexpr uint32_t RULES_TRIES = 64;

typedef struct {
    uint64_t s;
} rng_t;

typedef struct {
    net_field_t fields[NET_FIELDS_MOST];
    net_layout_t l;
    uint8_t base[RULES_STATE_MOST];
    uint8_t now[RULES_STATE_MOST];
} world_t;

typedef bool (*rule_fn_t)(rng_t *r, bool mutant, char *fault);

typedef struct {
    const char *name;
    const char *mutant;
    rule_fn_t fn;
} rule_t;

typedef struct {
    uint64_t seeds[RULES_SEEDS_MOST];
    uint32_t count;
} seeds_t;

constexpr uint32_t CANDIDATES_MOST = 24;

typedef struct {
    net_candidate_t in[CANDIDATES_MOST];
    net_candidate_t out[CANDIDATES_MOST];
    net_budget_t b;
    uint32_t count;
} plan_t;

typedef struct {
    uint32_t room[CANDIDATES_MOST];
    uint64_t spent;
    uint32_t open;
} room_t;

void rng_seed(rng_t *r, uint64_t seed);

uint64_t rng_next(rng_t *r);

uint64_t rng_below(rng_t *r, uint64_t n);

void world_make(rng_t *r, world_t *w, uint32_t most);

void world_value(rng_t *r, const net_field_t *f, uint8_t *state);

void bump(const net_field_t *f, uint8_t *state);

size_t put_varint(uint8_t *at, uint64_t value);

size_t get_mask(const uint8_t *at, uint64_t *mask);

size_t fault_record(rng_t *r, world_t *w, uint8_t *rec, size_t len);

bool plan_check(plan_t *p, bool mutant, char *fault);

uint64_t priority(const net_candidate_t *c, uint64_t step);

bool world_same(const net_layout_t *l, const uint8_t *a, const uint8_t *b,
    uint32_t *at);

bool rule_quantize(rng_t *r, bool mutant, char *fault);

bool rule_delta(rng_t *r, bool mutant, char *fault);

bool rule_refuse(rng_t *r, bool mutant, char *fault);

bool rule_layout(rng_t *r, bool mutant, char *fault);

bool rule_schedule(rng_t *r, bool mutant, char *fault);

#endif
