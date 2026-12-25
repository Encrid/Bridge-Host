/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef RULES_RPC_H
    #define RULES_RPC_H

    #include <stdint.h>
    #include <stdio.h>

    #include "bridge_host_inspector.h"

constexpr int RULES_TRIES = 64;
constexpr size_t RULES_TEXT = 16'384;
constexpr uint32_t RULES_PAGE = 2;
constexpr int RULES_SHOW = 160;
constexpr int RULES_REACH = 8;

enum rules_reach : uint32_t {
    REACH_VALID,
    REACH_CUT,
    REACH_TAIL,
    REACH_DEEP,
    REACH_SHALLOW,
    REACH_OVER,
    REACH_FIT
};

constexpr uint32_t REACH_EMPTY_BATCH = 6;
constexpr uint32_t REACH_METHOD_KIND = 7;

typedef struct {
    char text[RULES_TEXT];
    size_t len;
} text_t;

typedef struct {
    uint64_t state;
    const char *mutant;
    uint32_t *reach;
    char fault[512];
    text_t req;
    text_t want;
} gen_t;

typedef struct {
    const char *name;
    bool (*check)(gen_t *g);
    const char *const *items;
    int count;
} rule_t;

uint64_t next(gen_t *g);

uint32_t pick(gen_t *g, uint32_t n);

void put(text_t *t, const char *format, ...);

void put_space(gen_t *g, text_t *t);

void put_string(gen_t *g, text_t *t);

void put_number(gen_t *g, text_t *t);

void put_value(gen_t *g, text_t *t, int depth);

void put_request(gen_t *g, text_t *t, const char *id, bool params);

void want_error(gen_t *g, const char *id, int32_t code, const char *message);

void want_result(gen_t *g, const char *id);

bool ask(gen_t *g, uint32_t tokens, uint32_t bytes);

bool is(const gen_t *g, const char *mutant);

bool rule_parse(gen_t *g);

bool rule_request(gen_t *g);

bool rule_method(gen_t *g);

bool rule_params(gen_t *g);

bool rule_id(gen_t *g);

void mark(gen_t *g, uint32_t item);

#endif
