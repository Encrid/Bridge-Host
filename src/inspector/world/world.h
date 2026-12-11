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
constexpr int32_t WORLD_NONE = 1;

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
    uint32_t pad;
} world_item_t;

typedef struct {
    rpc_call_t *call;
    uint32_t used;
    uint32_t depth;
    uint32_t shown;
    uint32_t pad;
} world_t;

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

int32_t world_get_name(rpc_call_t *call, char *name);

int32_t world_get_id(rpc_call_t *call, uint64_t *id);

void world_put_head(json_writer_t *w, const world_type_t *t);

int32_t world_put_value(world_t *wd, const world_type_t *t,
    const uint8_t *value);

int32_t world_put_field(world_t *wd, const world_type_t *t,
    const bridge_field_t *f, const uint8_t *value);

int32_t world_put_scalar(world_t *wd, enum bridge_field_kind kind,
    const uint8_t *at);

int64_t world_read_int(const uint8_t *at, uint32_t size, bool sign);

int32_t world_take_tables(rpc_call_t *call);

int32_t world_put_cells(world_t *wd, uint64_t id);

#endif
