/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef RULES_WORLD_H
    #define RULES_WORLD_H

    #include <stdint.h>

    #include "world_fake.h"

constexpr int SEEDS_MOST = 4096;
constexpr int TRIES = 64;
constexpr size_t ASK_MOST = 4096;
constexpr uint32_t ENTITY_COUNT = 4;
constexpr int NAME_ROOM = 160;
constexpr uint32_t LIST_PAGE = 2;
constexpr uint32_t LIST_ROWS = 8;
constexpr uint32_t REFUSALS_MOST = 512;
constexpr size_t REFUSALS_TEXT = 1 << 16;
constexpr uint32_t REACH_MOST = 512;
constexpr int FORCED = 3;

typedef struct {
    int fault;
    uint32_t page;
    uint32_t room;
    const char *request;
    const char *error;
} refusal_t;

typedef struct {
    uint64_t seeds[SEEDS_MOST];
    int seed_count;
    int kept;
    char answer[RPC_TEXT_MOST];
    char twice[RPC_TEXT_MOST];
    char fault[ASK_MOST];
    refusal_t refusals[REFUSALS_MOST];
    uint32_t refusal_count;
    char text[REFUSALS_TEXT];
    int force;
    uint32_t reach_count;
    uint32_t reach[REACH_MOST];
    const char *reach_names[REACH_MOST];
} world_rules_t;

typedef struct {
    bool types;
    uint32_t count;
    uint32_t from;
    uint32_t most;
    bool given;
    uint32_t id;
    char request[ASK_MOST];
} page_ask_t;

typedef struct {
    uint32_t shape;
    uint32_t len;
    uint32_t number;
    bool escape;
    bool held;
    char name[NAME_ROOM + 8];
    char request[ASK_MOST];
} name_ask_t;

typedef const char *(*world_rule_fn_t)(world_rules_t *w, uint64_t *x,
    bool mutant);

uint32_t world_pick(uint64_t *x, uint32_t below);

const char *world_ask(world_rules_t *w, const refusal_t *r);

bool world_has_items(const page_ask_t *p, const char *a, uint32_t take);

int world_read_refusals(world_rules_t *w, const char *path);

void world_reach(world_rules_t *w, const char *name);

void world_reach_expect(world_rules_t *w, const char *const *names,
    uint32_t count);

void world_reach_refusals(world_rules_t *w);

int world_reach_check(const world_rules_t *w, const char *rule);

extern const char *const WORLD_PAGE_REACH[];

extern const uint32_t WORLD_PAGE_REACH_COUNT;

extern const char *const WORLD_NAME_REACH[];

extern const uint32_t WORLD_NAME_REACH_COUNT;

const char *world_page_fault(world_rules_t *w, uint64_t *x, bool wide);

const char *world_name_fault(world_rules_t *w, uint64_t *x, bool loose);

const char *world_refuse_fault(world_rules_t *w, uint64_t *x, bool swap);

#endif
