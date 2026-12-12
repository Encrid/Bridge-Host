/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_SAVE_H
    #define BRIDGE_HOST_SAVE_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge.h"
    #include "bridge_abi.h"

constexpr uint32_t SAVE_VERSION = 2;
constexpr uint32_t SAVE_WHY_MOST = 192;
constexpr uint32_t SAVE_NAME_MOST = 255;
constexpr uint32_t SAVE_NONE = UINT32_MAX;
constexpr uint32_t SAVE_LOST_MOST = 240;

enum save_ids : uint32_t {
    SAVE_KEEP_IDS = 1,
    SAVE_NEW_IDS = 2
};

typedef struct {
    const bridge_buffer_t *described;
    uint32_t described_count;
    uint32_t pad;
} save_type_t;

typedef struct {
    uint64_t id;
    const void *value;
    bool on;
    uint8_t pad[7];
} save_row_t;

typedef struct {
    uint32_t (*count_types)(void *ud);
    const save_type_t *(*get_type)(void *ud, uint32_t type);
    uint32_t (*count_rows)(void *ud, uint32_t type);
    save_row_t (*get_row)(void *ud, uint32_t type, uint32_t row);
    uint32_t (*get_text)(void *ud, const void *cell, const char **text);
    void *ud;
    const uint64_t *only;
    uint32_t only_count;
    uint32_t pad;
} save_source_t;

typedef struct {
    uint32_t (*find_type)(void *ud, const char *name, uint32_t len);
    const save_type_t *(*get_type)(void *ud, uint32_t type);
    int64_t (*relay)(void *ud, const bridge_relay_t *r);
    uint32_t (*spawn)(void *ud, uint64_t *ids, uint32_t count, bool keep);
    bool (*attach)(void *ud, uint64_t id, uint32_t type, const void *value);
    bool (*put_text)(void *ud, void *cell, const char *text, uint32_t len);
    bool (*set_on)(void *ud, uint64_t id, uint32_t type, bool on);
    bool (*finish)(void *ud);
    void *ud;
} save_target_t;

typedef struct {
    const void *bytes;
    size_t len;
    const char *const *losses;
    uint32_t loss_count;
    enum save_ids ids;
} save_load_config_t;

typedef struct {
    uint32_t types;
    uint32_t entities;
    uint32_t values;
    uint32_t losses;
    uint32_t cuts;
    char why[SAVE_WHY_MOST];
    char lost[SAVE_WHY_MOST];
    char cut[SAVE_WHY_MOST];
} save_result_t;

typedef struct {
    int (*count_types)(void *ud);
    int64_t (*describe)(void *ud, const char *name, uint32_t index,
        bridge_buffer_t out);
    int (*list_tables)(void *ud, bridge_table_row_t *out, int max);
    int (*table_types)(void *ud, uint32_t table, uint32_t *out, int max);
    int (*read_column)(void *ud, uint32_t table, uint32_t type,
        bridge_column_t *out);
    int (*read_cells)(void *ud, uint32_t type, bridge_cell_t *out, int max);
    int (*read_text)(void *ud, uint32_t at, uint32_t len, const char **bytes);
    void *ud;
} save_reads_t;

typedef struct {
    int (*spawn)(void *ud, const char *identity, uint64_t *ids,
        uint32_t count);
    int (*spawn_at)(void *ud, const uint64_t *ids, uint32_t count);
    int64_t (*alloc)(void *ud, const char *identity, const void *bytes,
        uint32_t len);
    int (*write)(void *ud, const char *identity, const bridge_edit_t *edits,
        uint32_t count);
    int64_t (*relay)(void *ud, const bridge_relay_t *r);
    void *ud;
    const char *identity;
    uint32_t changes;
    uint32_t pad;
} save_writes_t;

typedef struct save_world save_world_t;

[[nodiscard]] size_t save_size(const save_source_t *s);

[[nodiscard]] size_t save_write(const save_source_t *s, void *bytes,
    size_t len);

[[nodiscard]] int save_load(const save_target_t *t,
    const save_load_config_t *c, save_result_t *r);

[[nodiscard]] save_world_t *save_world_open(const save_reads_t *r, char *why);

[[nodiscard]] save_source_t save_world_source(save_world_t *w);

[[nodiscard]] bool save_world_target(save_world_t *w,
    const save_writes_t *wr, save_target_t *t);

void save_world_close(save_world_t *w);

#endif
