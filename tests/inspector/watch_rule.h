/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef WATCH_RULE_H
    #define WATCH_RULE_H

    #include "world_fake.h"

constexpr uint32_t WATCH_TABLES_MOST = 16;

typedef struct {
    int fault;
    uint32_t tables;
    uint64_t state;
    uint64_t seed;
    int64_t now;
    uint32_t pass;
    uint32_t from;
    uint32_t page;
    uint32_t pad;
    inspector_source_t source;
    inspector_t *in;
    int64_t changed[WATCH_TABLES_MOST];
    uint32_t made_from[WATCH_TABLES_MOST];
    uint32_t made_pass[WATCH_TABLES_MOST];
    bool pending[WATCH_TABLES_MOST];
} watch_world_t;

typedef struct {
    uint32_t since;
    uint32_t from;
    uint32_t most;
    uint32_t pad;
    int64_t tick;
} watch_ask_t;

uint32_t watch_random(watch_world_t *w, uint32_t most);

void watch_change(watch_world_t *w);

bool watch_open(watch_world_t *w, uint64_t seed);

#endif
