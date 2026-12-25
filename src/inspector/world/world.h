/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef WORLD_H
    #define WORLD_H

    #include "rpc.h"

static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);

constexpr uint32_t WORLD_DEPTH_MOST = 8;
constexpr uint32_t WORLD_NAME_MOST = 128;
constexpr uint32_t WORLD_QUERY_MOST = 1024;
constexpr uint32_t WORLD_TERMS_MOST = 32;
constexpr int32_t WORLD_NONE = 1;
constexpr uint32_t WORLD_UNSIGNED = 1U << 8;
constexpr uint32_t WORLD_EITHER = 1U << 9;

typedef struct {
    const bridge_description_t *d;
    const uint8_t *at;
    uint32_t size;
    uint32_t pad;
} world_type_t;

typedef struct {
    const bridge_field_t *f;
    world_type_t sub;
    uint32_t size;
    enum bridge_field_kind kind;
} world_item_t;

typedef struct {
    rpc_call_t *call;
    bridge_list_ref_t of;
    const uint8_t *base;
    uint8_t *out;
    uint32_t used;
    uint32_t depth;
    uint32_t shown;
    uint32_t pad;
} world_t;

typedef struct {
    world_t wd;
    int32_t code;
    uint32_t pad;
} world_names_t;

typedef struct {
    const void *items;
    int64_t count;
    uint32_t room;
    uint32_t pad;
} world_list_t;

typedef struct {
    uint64_t id;
    uint32_t table;
    uint32_t row;
    bool found;
    uint8_t pad[7];
} world_place_t;

int32_t world_describe(world_t *wd, const char *name, uint32_t index,
    world_type_t *t);

const char *world_text(const world_type_t *t, uint32_t at, uint32_t len);

int32_t world_bad(world_t *wd);

void world_put_system(json_writer_t *w, const bridge_system_row_t *row,
    uint32_t index);

int32_t world_get_systems(rpc_call_t *call, int *count);

void world_put_systems(rpc_call_t *call, const rpc_page_t *page);

int32_t world_get_system(rpc_call_t *call, uint32_t *index, int *count);

int32_t world_put_switch(rpc_call_t *call, uint32_t system);

rpc_run_t world_find_systems(const rpc_call_t *call, int32_t method);

int32_t world_find_type(world_t *wd, const char *name, world_type_t *t);

int32_t world_check_writer(rpc_call_t *call);

int32_t world_build(world_t *wd, const world_type_t *t, int32_t value,
    uint8_t **out);

int32_t world_write(world_t *wd, const bridge_edit_t *e, const char *refused,
    const char *done);

int32_t world_take_target(world_t *wd, uint64_t *id, world_type_t *t);

rpc_run_t world_find_changes(const rpc_call_t *call, int32_t method);

int32_t world_find_place(rpc_call_t *call, world_place_t *p);

int32_t world_find_cell(world_t *wd, uint32_t type, uint64_t id,
    const bridge_cell_t **cell);

int32_t world_get_name(rpc_call_t *call, char *name);

int32_t world_get_id(rpc_call_t *call, uint64_t *id);

bool world_in_cells(enum bridge_storage storage);

void world_put_on(json_writer_t *w, const uint64_t *bits, uint32_t row);

void world_put_head(json_writer_t *w, const world_type_t *t);

int32_t world_put_value(world_t *wd, const world_type_t *t,
    const uint8_t *value);

int32_t world_put_field(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, const uint8_t *value);

int32_t world_put_scalar(world_t *wd, enum bridge_field_kind kind,
    const uint8_t *at);

int32_t world_put_list(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, const uint8_t *value);

int64_t world_read_list(world_t *wd, const uint8_t *head, world_list_t *out);

int32_t world_find_message(world_t *wd, const char *name, world_type_t *t);

int32_t world_take_top(world_t *wd, uint64_t len, uint8_t **out);

int64_t world_read_int(const uint8_t *at, uint32_t size, bool sign);

int32_t world_take_tables(rpc_call_t *call);

int32_t world_take_types(rpc_call_t *call, uint32_t table, uint32_t *out);

int32_t world_field_type(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, world_type_t *sub);

void world_clear(uint8_t *out, uint32_t count, uint32_t size);

bool world_is_whole(uint32_t size);

int32_t world_misfit(world_t *wd);

int32_t world_take_value(world_t *wd, const world_type_t *t, int32_t token,
    uint8_t *out);

int32_t world_take_scalar(world_t *wd, enum bridge_field_kind kind,
    int32_t token, uint8_t *out);

bool world_is_field(const world_t *wd, const world_type_t *t,
    const bridge_field_t *f, uint32_t key);

int32_t world_take_field(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, int32_t token);

int32_t world_take_int(world_t *wd, int32_t token, uint32_t size,
    int64_t *value);

int32_t world_take_u64(world_t *wd, int32_t token, uint8_t *out);

int32_t world_take_real(world_t *wd, enum bridge_field_kind kind,
    int32_t token, uint8_t *out);

int32_t world_put_cells(world_t *wd, uint64_t id);

int32_t world_read_one(world_t *wd, const world_type_t *t, uint64_t id,
    int *state);

#endif
