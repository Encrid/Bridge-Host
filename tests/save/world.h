/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef WORLD_H
    #define WORLD_H

    #include "fake.h"

constexpr uint32_t WORLD_TYPES = 5;
constexpr uint32_t WORLD_SET = 4;
constexpr uint32_t WORLD_ROOM = 384;
constexpr uint32_t WORLD_ROWS = 8;
constexpr uint32_t WORLD_CELL = 32;
constexpr uint32_t WORLD_ARENA = 256;

enum world_relay : uint8_t {
    RELAY_SAME = 0,
    RELAY_LOSS = 1,
    RELAY_REFUSE = 2,
    RELAY_LONG = 3,
    RELAY_BAD = 4,
    RELAY_ROW = 5,
    RELAY_OPEN = 6
};

typedef struct {
    uint64_t id;
    uint8_t cell[WORLD_CELL];
    bool on;
    uint8_t pad[7];
} world_row_t;

typedef struct {
    alignas(8) uint8_t room[WORLD_TYPES][WORLD_SET][WORLD_ROOM];
    bridge_buffer_t sets[WORLD_TYPES][WORLD_SET];
    save_type_t types[WORLD_TYPES];
    world_row_t rows[WORLD_TYPES][WORLD_ROWS];
    uint32_t counts[WORLD_TYPES];
    uint32_t type_count;
    uint64_t spawned[WORLD_ROWS * WORLD_TYPES];
    uint32_t spawn_count;
    uint32_t refuse;
    uint32_t relays;
    enum world_relay relay;
    uint8_t pad[3];
    char arena[WORLD_ARENA];
    uint32_t arena_used;
    uint32_t pad2;
} world_t;

typedef struct {
    const char *name;
    uint8_t keys[WORLD_TYPES];
    uint8_t count;
    enum world_relay relay;
    uint8_t pad;
} shape_t;

typedef struct {
    const char *name;
    uint32_t base;
    uint32_t at;
    uint8_t value;
    bool rehash;
    int8_t grow;
    uint8_t pad;
} forge_t;

constexpr size_t SAVE_ROOM = 4096;

typedef struct {
    uint8_t bytes[SAVE_ROOM];
    size_t len;
    uint64_t only[WORLD_ROWS];
    world_t from;
    world_t into;
    save_load_config_t c;
} test_t;

typedef struct {
    const char *name;
    const char *from;
    const char *shape;
    uint32_t refuse;
    bool taken;
    uint8_t pad[3];
} setup_t;

void world_fill(world_t *w);

bool forge(const char *name, uint8_t *bytes, size_t *len);

bool world_shape(world_t *w, const char *variant);

save_source_t world_get_source(world_t *w);

save_target_t world_get_target(world_t *w);

const save_type_t *world_get_type(void *ud, uint32_t type);

void world_print(const world_t *w);

uint32_t world_find_type(void *ud, const char *name, uint32_t len);

bool world_is_free(void *ud, uint64_t id);

uint64_t world_spawn(void *ud, uint64_t id);

bool world_attach(void *ud, uint64_t id, uint32_t type, const void *value);

bool world_put_text(void *ud, void *cell, const char *text, uint32_t len);

bool world_set_on(void *ud, uint64_t id, uint32_t type, bool on);

int64_t world_relay(void *ud, const bridge_relay_t *r);

bool world_finish(void *ud);

#endif
