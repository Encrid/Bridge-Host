/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef CHANGES_H
    #define CHANGES_H

    #include "world_fake.h"

constexpr uint32_t CHANGE_SEEDS = 4096;
constexpr uint32_t CHANGE_TRIALS = 64;
constexpr uint32_t CHANGE_FIELDS = 8;
constexpr uint32_t CHANGE_ITEMS = 5;
constexpr uint32_t CHANGE_BYTES = 512;
constexpr uint32_t CHANGE_PAIR = 8;
constexpr uint32_t CHANGE_REACH = 4;
constexpr size_t CHANGE_TEXT = 16'384;

enum change_type : uint32_t {
    CHANGE_ROOT = 0,
    CHANGE_INNER = 1,
    CHANGE_WHOLE = 2,
    CHANGE_TYPES = 3
};

typedef struct {
    uint64_t seeds[CHANGE_SEEDS];
    uint64_t x;
    uint32_t seed_count;
    uint32_t reach[CHANGE_REACH];
    bool mutant;
    bool wrote;
    uint8_t pad[2];
    fake_type_t types[CHANGE_TYPES];
    fake_field_t fields[CHANGE_FIELDS];
    uint8_t old[CHANGE_BYTES];
    uint8_t now[CHANGE_BYTES];
    uint8_t got[CHANGE_BYTES];
    char text[CHANGE_TEXT];
    char answer[CHANGE_TEXT];
    size_t len;
} change_t;

typedef struct {
    const char *name;
    const char *(*check)(void);
    const char *mutant;
    const char *reach[CHANGE_REACH];
} change_rule_t;

change_t *change_get(void);

uint32_t change_pick(uint32_t below);

void change_say(const char *format, ...);

void change_draw_types(void);

void change_draw_whole(uint8_t *to);

void change_draw_inner(uint8_t *to);

void change_draw_items(const fake_field_t *f, uint8_t *to);

void change_draw_field(const fake_field_t *f);

uint32_t change_item_size(const fake_field_t *f);

bool change_send(void);

const char *change_check_set(void);

const char *change_check_sizes(void);

#endif
