/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef WORLD_H
    #define WORLD_H

    #include "bridge_host_save.h"

constexpr uint32_t WORLD_TYPES = 5;
constexpr uint32_t WORLD_ROWS = 8;
constexpr uint32_t WORLD_CELL = 32;
constexpr uint32_t WORLD_ARENA = 256;

typedef struct {
    const char *text;
    uint32_t len;
    uint32_t pad;
} world_text_t;

typedef struct {
    uint64_t id;
    uint8_t cell[WORLD_CELL];
    bool on;
    uint8_t pad[7];
} world_row_t;

typedef struct {
    const save_type_t *types[WORLD_TYPES];
    world_row_t rows[WORLD_TYPES][WORLD_ROWS];
    uint32_t counts[WORLD_TYPES];
    uint32_t type_count;
    uint64_t spawned[WORLD_ROWS * WORLD_TYPES];
    uint32_t spawn_count;
    uint32_t refuse;
    char arena[WORLD_ARENA];
    uint32_t arena_used;
    uint32_t pad;
} world_t;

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
    const char *shape;
    uint32_t refuse;
    bool taken;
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

#endif
