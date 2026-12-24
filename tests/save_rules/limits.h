/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef LIMITS_H
    #define LIMITS_H

    #include "fake.h"

constexpr uint32_t LIMIT_TYPES = 8;
constexpr uint32_t LIMIT_FIELDS = 40;
constexpr uint32_t LIMIT_ROOM = 1U << 15;
constexpr uint32_t LIMIT_NAME = 100;
constexpr uint32_t LIMIT_WIDE = 256;
constexpr size_t LIMIT_FILE = 1U << 19;
constexpr uint32_t LIMIT_SEEN = 4096;
constexpr uint32_t LIMIT_ITEMS = 3000;
constexpr uint32_t LIMIT_SMALL = 1U << 16;
constexpr uint64_t LIMIT_STEPS = 1U << 26;
constexpr uint32_t LIMIT_LONG = 1U << 27;
constexpr uint32_t LIMIT_TABLES = 5;
constexpr uint32_t LIMIT_IDS = 1024;
constexpr uint32_t TEXT_NAMES = 16;
constexpr uint32_t TEXT_NAME = 48;
constexpr uint32_t TEXT_ROOM = 1024;
constexpr uint32_t TEXT_CUT = 239;

typedef struct {
    alignas(8) uint8_t room[LIMIT_TYPES][LIMIT_ROOM];
    fake_type_t types[LIMIT_TYPES];
    fake_field_t fields[LIMIT_TYPES][LIMIT_WIDE];
    bridge_buffer_t set[LIMIT_TYPES];
    save_type_t type;
    uint32_t rows[LIMIT_TYPES];
    uint32_t row_types;
    uint32_t row_calls;
    uint32_t seen[LIMIT_SEEN];
    uint32_t seen_count;
    uint32_t item_count;
    uint8_t items[LIMIT_ITEMS];
    uint8_t value[16];
    const char *lost;
    int64_t lost_len;
    uint32_t attached;
    uint32_t pad;
} limit_t;

typedef struct {
    char names[TEXT_NAMES][TEXT_NAME];
    const char *list[TEXT_NAMES];
    char text[TEXT_ROOM];
    uint32_t count;
    uint32_t pad;
} text_t;

typedef struct {
    uint32_t types;
    uint32_t wide;
    uint32_t leaf;
    uint32_t roots;
    uint32_t len;
    uint32_t find;
    uint64_t steps;
} limit_paths_t;

limit_t *limit_get(void);

const char *limit_name(uint32_t type);

void limit_lengthen(uint32_t len);

uint32_t limit_draw_roots(void);

uint64_t limit_share(uint32_t roots, bool many);

size_t limit_find_set(const uint8_t *bytes, uint32_t type);

void limit_seal(uint8_t *bytes, size_t len);

bool limit_loads(const uint8_t *bytes, size_t len);

bool limit_opens(void);

void limit_clear(uint32_t types);

fake_field_t *limit_add(uint32_t type, enum bridge_field_kind kind,
    uint32_t offset, uint32_t count);

void limit_describe(uint32_t types);

void limit_draw_rows(uint64_t *x, bool wide);

const save_type_t *limit_get_type(void *ud, uint32_t type);

uint32_t limit_find_type(void *ud, const char *name, uint32_t len);

bool limit_is_taken(void);

save_source_t limit_get_source(void);

save_reads_t limit_get_reads(void);

int limit_read_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out);

save_target_t limit_get_target(void);

void text_spoil(char *text, uint32_t kind);

const char *seed_inside(uint64_t x, bool mutant);

const char *seed_heads(uint64_t x, bool mutant);

const char *seed_arrays(uint64_t x, bool mutant);

const char *seed_paths(uint64_t x, bool mutant);

const char *seed_refs(uint64_t x, bool mutant);

const char *seed_tables(uint64_t x, bool mutant);

const char *seed_losses(uint64_t x, bool mutant);

const char *seed_quotes(uint64_t x, bool mutant);

const char *seed_rows(uint64_t x, bool mutant);

const char *seed_items(uint64_t x, bool mutant);

#endif
