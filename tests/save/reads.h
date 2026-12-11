/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef READS_H
    #define READS_H

    #include "bridge_host_save.h"

constexpr uint32_t FAKE_TYPES = 9;
constexpr uint32_t FAKE_ROOM = 2048;
constexpr uint32_t FAKE_BIG = 1 << 20;
constexpr int FAKE_PASS = 26;
constexpr uint32_t MIRROR_ARENA = 256;

enum fake_fault : int {
    FAKE_NONE = 0,
    FAKE_COUNT = 1,
    FAKE_DESCRIBE = 2,
    FAKE_SIZE_CHANGE = 3,
    FAKE_SHORT = 4,
    FAKE_FIELDS_ALIGN = 5,
    FAKE_FIELDS_OUT = 6,
    FAKE_NAME_OUT = 7,
    FAKE_FIELD_NAME = 8,
    FAKE_FIELD_TYPE = 9,
    FAKE_FIELD_KIND = 10,
    FAKE_NAME_EMPTY = 11,
    FAKE_NAME_LONG = 12,
    FAKE_STRUCT_EMPTY = 13,
    FAKE_UNKNOWN_VEC = 14,
    FAKE_LOOP = 15,
    FAKE_PATH_LONG = 16,
    FAKE_TEXTS_LONG = 17,
    FAKE_PTS_PAST = 18,
    FAKE_MODE_EMPTY = 19,
    FAKE_UNKNOWN_MODE = 20,
    FAKE_MODE_WIDTH = 21,
    FAKE_ALIVE_PAST = 22,
    FAKE_TAGS_PAST = 23,
    FAKE_GROW = 24,
    FAKE_GROW_NAME = 25,
    FAKE_TABLES = 26,
    FAKE_TABLES_CHANGE = 27,
    FAKE_TABLE_TYPES = 28,
    FAKE_TYPES_CHANGE = 29,
    FAKE_TYPE_PAST = 30,
    FAKE_COLUMN = 31,
    FAKE_CELLS = 32,
    FAKE_CELLS_CHANGE = 33,
    FAKE_ROWS_MORE = 34,
    FAKE_ROWS_FEWER = 35,
    FAKE_HUGE = 36,
    FAKE_TEXT = 37,
    FAKE_INDEX_LONG = 38,
    FAKE_TYPES_TWICE = 39,
    FAKE_ALL_ON = 40
};

enum write_fault : int {
    WRITE_OFF = 1,
    WRITE_SPAWN = 2,
    WRITE_SPAWN_ONCE = 4,
    WRITE_ALLOC = 8,
    WRITE_LIST = 16,
    WRITE_KEEP = 32
};

typedef struct {
    const char *name;
    enum bridge_field_kind kind;
    uint32_t offset;
    uint32_t count;
    const char *type;
} fake_field_t;

typedef struct {
    const char *name;
    enum bridge_kind kind;
    uint32_t size;
    enum bridge_storage storage;
    const fake_field_t *fields;
    uint32_t field_count;
    uint32_t pad;
} fake_type_t;

typedef struct {
    int fault;
    int describes;
    int cells;
    int types;
} fake_t;

typedef struct {
    int fault;
    uint32_t at;
    const char *type;
    uint32_t value;
    uint32_t pad;
} fake_spoil_t;

typedef struct {
    int32_t hp;
    float pos[2];
    uint8_t mode;
    uint8_t sentinel;
    uint16_t flags;
    bridge_text_t name;
    bridge_text_t tags[2];
    float pts[4];
    bool alive;
    uint8_t pad[7];
} fake_body_t;
static_assert(sizeof(fake_body_t) == 64);

typedef struct {
    save_source_t source;
    char arena[MIRROR_ARENA];
    uint32_t used;
    uint32_t pad;
} mirror_t;

typedef struct {
    mirror_t mirror;
    int fault;
    uint32_t spawns;
    uint64_t next;
} writer_t;

uint32_t fake_build(fake_t *f, const char *name, uint32_t index,
    uint8_t *out);

void fake_spoil(const fake_type_t *t, int fault, uint8_t *out, uint32_t *end);

save_reads_t fake_get_reads(fake_t *f);

int fake_count_types(void *ud);

int fake_read_cells(void *ud, uint32_t type, bridge_cell_t *out, int max);

int fake_read_text(void *ud, uint32_t at, uint32_t len, const char **bytes);

save_target_t mirror_get_target(mirror_t *m);

bool mirror_attach(void *ud, uint64_t id, uint32_t type, const void *value);

bool mirror_put_text(void *ud, void *cell, const char *text, uint32_t len);

bool mirror_set_on(void *ud, uint64_t id, uint32_t type, bool on);

bool mirror_finish(void *ud);

save_writes_t writer_get_writes(writer_t *wr, uint32_t changes);

int writes_run(char **words);

int reads_run(int count, char **words);

#endif
