/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_REPLICA_RULES_H
    #define TEST_NET_REPLICA_RULES_H

    #include "replica.h"
    #include "rig.h"

constexpr uint32_t SEEDS_MOST = 4096;
constexpr uint32_t ROUNDS = 48;
constexpr uint32_t QUIET = 12;
constexpr uint32_t FAULTS = 14;
constexpr size_t GRAM = 64;
constexpr uint32_t REACH_MOST = 16;
constexpr size_t FAULT_MOST = 512;
constexpr uint32_t REACH_DROP = 5;
constexpr uint32_t REACH_DUPLICATE = 6;
constexpr uint32_t REACH_SWAP = 7;
constexpr uint32_t CONVERGE_REACH = 8;

typedef struct {
    uint64_t seeds[SEEDS_MOST];
    uint32_t n;
    uint32_t pad;
} book_t;

typedef struct {
    uint64_t seed;
    uint32_t reach[REACH_MOST];
    char fault[FAULT_MOST];
    bool mutant;
    uint8_t pad[7];
} try_t;

typedef struct {
    uint8_t b[GRAM];
    size_t len;
    char text[NET_WHY_MOST];
} gram_t;

typedef struct {
    uint64_t step;
    uint64_t id;
    uint32_t index;
    uint32_t extra;
} draw_t;

typedef void (*fault_fn_t)(gram_t *g, uint64_t *x, const draw_t *d);

uint64_t next(uint64_t *x);

uint32_t pick(uint64_t *x, uint32_t n);

rig_t *open_rig(const char *const *words, uint32_t count);

void close_rig(rig_t *r);

void say(rig_t *r, const char *fmt, uint32_t a, int b);

void disturb(pipe_t *p, uint64_t *x, uint32_t *reach);

[[nodiscard]] bool converge(try_t *t);

[[nodiscard]] bool refuse(try_t *t);

void fault_of(gram_t *g, uint32_t f, uint64_t *x);

void fault_short(gram_t *g, uint64_t *x, const draw_t *d);

void fault_version(gram_t *g, uint64_t *x, const draw_t *d);

void fault_kind(gram_t *g, uint64_t *x, const draw_t *d);

void fault_empty(gram_t *g, uint64_t *x, const draw_t *d);

void fault_zero(gram_t *g, uint64_t *x, const draw_t *d);

void fault_past(gram_t *g, uint64_t *x, const draw_t *d);

void fault_twice(gram_t *g, uint64_t *x, const draw_t *d);

void fault_entry(gram_t *g, uint64_t *x, const draw_t *d);

void fault_ends(gram_t *g, uint64_t *x, const draw_t *d);

void fault_varint(gram_t *g, uint64_t *x, const draw_t *d);

void fault_base(gram_t *g, uint64_t *x, const draw_t *d);

void fault_mask(gram_t *g, uint64_t *x, const draw_t *d);

void fault_range(gram_t *g, uint64_t *x, const draw_t *d);

void fault_delta(gram_t *g, uint64_t *x, const draw_t *d);

void gram_entry(gram_t *g, uint64_t id, uint8_t base, int hp);

#endif
