/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef RULES_SAVE_H
    #define RULES_SAVE_H

    #include "world.h"

constexpr int RULE_SEEDS = 4096;
constexpr int RULE_TRIALS = 24;
constexpr int RULE_REACH = 4;

typedef struct {
    uint64_t seeds[RULE_SEEDS];
    int count;
    int pad;
} seeds_t;

typedef struct {
    uint64_t steps;
    uint32_t counts[RULE_REACH];
    int index;
    int trial;
    const char *cut;
} reach_t;

typedef struct {
    uint32_t type;
    uint32_t at;
    uint32_t width;
    uint32_t most;
} list_t;

typedef const char *(*rule_check_fn_t)(uint64_t x, bool mutant);

typedef struct {
    const char *name;
    rule_check_fn_t check;
    const char *mutant;
    const char *items[RULE_REACH];
} rule_t;

uint64_t rule_next(uint64_t *x);

reach_t *rule_reach(void);

int rule_reach_check(const rule_t *rule);

uint32_t rule_cell_size(const world_t *w, uint32_t type);

void rule_spoil(uint64_t *x, uint8_t *at, uint32_t len);

void rule_make_world(world_t *w, uint64_t *x);

size_t rule_write(world_t *w, uint8_t *bytes, const char **fault);

int rule_load(world_t *into, const save_load_config_t *c, save_result_t *r);

uint64_t rule_get_id(uint64_t id, bool keep);

const world_row_t *rule_find_row(const world_t *w, uint32_t type,
    uint64_t id);

void rule_spoil_counts(world_t *w, uint64_t *x);

const char *rule_same_lists(const world_t *from, const world_t *into,
    bool keep);

const char *rule_same(const world_t *from, const world_t *into, bool keep);

const char *seed_roundtrip(uint64_t x, bool mutant);

const char *seed_only(uint64_t x, bool mutant);

const char *seed_damage(uint64_t x, bool mutant);

const char *seed_remap(uint64_t x, bool mutant);

#endif
