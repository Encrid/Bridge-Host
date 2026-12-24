/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef WORLD_FAKE_H
    #define WORLD_FAKE_H

    #include "rpc_test.h"

constexpr uint32_t FAKE_TYPES = 12;
constexpr uint32_t FAKE_HIT = 10;
constexpr uint32_t FAKE_ROOM = 4096;
constexpr uint32_t FAKE_BIG = 1 << 20;

enum fake_fault : int {
    FAKE_NONE = 0,
    FAKE_COUNT = 10,
    FAKE_COUNT_MORE = 11,
    FAKE_DESCRIBE = 12,
    FAKE_SIZE_CHANGE = 13,
    FAKE_SHORT = 14,
    FAKE_FIELDS_ALIGN = 15,
    FAKE_CONSTANTS_ALIGN = 16,
    FAKE_FIELDS_OUT = 17,
    FAKE_CONSTANTS_OUT = 18,
    FAKE_NAME_AT = 19,
    FAKE_NAME_LEN = 20,
    FAKE_FIELD_KIND = 21,
    FAKE_FIELD_NAME = 22,
    FAKE_FIELD_TYPE_OUT = 23,
    FAKE_TYPE_EMPTY = 24,
    FAKE_TYPE_LONG = 25,
    FAKE_UNKNOWN_TYPE = 26,
    FAKE_FIELD_PAST = 27,
    FAKE_ENUM_SIZE = 28,
    FAKE_CONSTANT_NAME = 29,
    FAKE_BITMASK_NAME = 30,
    FAKE_DECLARED_KIND = 31,
    FAKE_TABLES = 32,
    FAKE_TABLES_MANY = 33,
    FAKE_HUGE = 34,
    FAKE_TABLE_TYPES = 35,
    FAKE_TYPES_MANY = 36,
    FAKE_TABLE_TYPE_UNKNOWN = 37,
    FAKE_COLUMN = 38,
    FAKE_CELLS = 39,
    FAKE_CELLS_MANY = 40,
    FAKE_TEXT = 41,
    FAKE_LOOP = 42,
    FAKE_STORAGE = 43,
    FAKE_LIST = 44,
    FAKE_LIST_TYPE = 45,
    FAKE_LIST_ROOM = 46,
    FAKE_LIST_PAST = 47,
    FAKE_MESSAGES = 48,
    FAKE_MESSAGES_CHANGE = 49,
    FAKE_WRITE = 50,
    FAKE_READ_ONLY = 51,
    FAKE_HIT_TEXT = 52,
    FAKE_HIT_KIND = 53,
    FAKE_HIT_PAST = 54,
    FAKE_HIT_NAME = 55,
    FAKE_HIT_HUGE = 56,
    FAKE_LIST_TEXT = 57,
    FAKE_LIST_UNNAMED = 58,
    FAKE_LIST_LONG = 59,
    FAKE_VEC_KIND = 60,
    FAKE_SYSTEMS = 61,
    FAKE_SYSTEMS_MANY = 62,
    FAKE_TERMS = 63,
    FAKE_TERMS_MANY = 64,
    FAKE_TERM_OPER = 65,
    FAKE_TERM_ACCESS = 66,
    FAKE_TERM_TYPE = 67,
    FAKE_AFTER = 68,
    FAKE_AFTER_MANY = 69,
    FAKE_NO_SYSTEMS = 70,
    FAKE_NO_TERMS = 71,
    FAKE_SPAWN = 72,
    FAKE_NO_WRITE = 73,
    FAKE_LOOP_UNNAMED = 74,
    FAKE_COLUMN_EMPTY = 75,
    FAKE_SKIP = 76,
    FAKE_MATCH = 77,
    FAKE_MATCH_MANY = 78,
    FAKE_NO_MATCH = 79,
    FAKE_READ_VALUE = 80,
    FAKE_NO_READ_VALUE = 81,
    FAKE_SWITCH = 82,
    FAKE_SYSTEM_ON = 83,
    FAKE_SYSTEM_ON_TWO = 84,
    FAKE_NO_SWITCH = 85,
    FAKE_READ_VALUE_FOUR = 86,
    FAKE_SYSTEMS_SWAP = 87,
    FAKE_TICK = 88,
    FAKE_CHANGES = 89,
    FAKE_CHANGES_MANY = 90,
    FAKE_NO_WATCH = 91,
    FAKE_CHANGE_TYPE = 92,
    FAKE_TICK_LATER = 93,
    FAKE_KEPT = 94
};

typedef struct {
    int fault;
    uint32_t at;
    const char *type;
    uint32_t value;
    uint32_t pad;
} fake_spoil_t;

typedef struct {
    uint32_t table;
    uint32_t type;
    const void *base;
    const uint64_t *bits;
    uint32_t stride;
    uint32_t pad;
} fake_column_t;

typedef struct {
    const char *name;
    enum bridge_field_kind kind;
    uint32_t offset;
    uint32_t count;
    const char *type;
} fake_field_t;

typedef struct {
    const char *name;
    int64_t value;
} fake_constant_t;

typedef struct {
    const char *name;
    enum bridge_kind kind;
    uint32_t size;
    uint32_t align;
    enum bridge_storage storage;
    const fake_field_t *fields;
    uint32_t field_count;
    const fake_constant_t *constants;
    uint32_t constant_count;
} fake_type_t;

typedef struct {
    bool alive;
    char c;
    int8_t i8;
    uint8_t u8;
    int16_t i16;
    uint16_t u16;
    int32_t i32;
    uint32_t u32;
    int64_t i64;
    uint64_t u64;
    float f;
    uint8_t pad0[4];
    double d;
    int32_t mode;
    uint32_t flags;
    bridge_text_t name[2];
    float pos[2];
    char label[6];
    int16_t pair[2];
    uint8_t pad1[6];
    bridge_ref_keep_t keep;
    bridge_ref_clear_t clear;
    bridge_ref_cascade_t cascade;
} fake_body_t;
static_assert(sizeof(fake_body_t) == 120);

typedef struct {
    uint64_t target;
    float power;
    int32_t mode;
    uint32_t flags;
    float at[2];
    char code[4];
    int16_t steps[2];
    bool ok;
    uint8_t tier;
    uint8_t pad[2];
    double ratio;
    uint64_t big;
} fake_hit_t;
static_assert(sizeof(fake_hit_t) == 56);

const fake_type_t *fake_find(const char *name, uint32_t index, int fault);

uint32_t fake_build(const fake_type_t *t, int fault, uint8_t *out);

void fake_spoil(const fake_type_t *t, int fault, uint8_t *out, uint32_t *end);

void fake_add_world(inspector_source_t *s);

void fake_add_changes(inspector_source_t *s);

int fake_count_types(void *ud);

int fake_read_cells(void *ud, uint32_t type, bridge_cell_t *out, int max);

int64_t fake_read_list(void *ud, bridge_list_ref_t ref, const void **items,
    uint32_t *room);

int fake_read_messages(void *ud, uint32_t type, void *out, uint32_t len);

int fake_write(void *ud, const char *identity, const bridge_edit_t *edits,
    uint32_t count);

int world_test_run(int count, char **words);

int watch_rule_run(int count, char **words);

void fake_add_systems(inspector_source_t *s);

const inspector_source_t *fake_source(const inspector_source_t *keep);

int fake_read_value(void *ud, uint64_t id, uint32_t type,
    bridge_buffer_t out);

int fake_set_system(void *ud, uint32_t system, bool on);

int fake_system_on(void *ud, uint32_t system);

int fake_match(void *ud, const bridge_match_t *query, uint64_t *out,
    int max);

#endif
