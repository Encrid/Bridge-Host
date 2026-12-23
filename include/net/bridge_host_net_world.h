/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_NET_WORLD_H
    #define BRIDGE_HOST_NET_WORLD_H

    #include "bridge_host_net.h"

constexpr uint32_t NET_CHANGED_ROWS = UINT32_MAX;
constexpr uint32_t NET_EDIT_ATTACH = 1;
constexpr uint32_t NET_EDIT_DESTROY = 3;

typedef struct {
    uint32_t table;
    uint32_t type;
} net_changed_t;

typedef struct {
    uint32_t table;
    uint32_t rows;
    const uint64_t *ids;
    uint8_t kept;
    uint8_t pad[7];
} net_table_t;

typedef struct {
    const void *base;
    const uint64_t *bits;
    uint32_t stride;
    uint32_t rows;
} net_column_t;

typedef struct {
    uint32_t kind;
    uint32_t type;
    uint64_t id;
    const void *value;
} net_edit_t;

typedef struct {
    uint32_t index;
    uint32_t size;
    bool table;
    uint8_t pad[7];
} net_found_t;

typedef struct {
    int64_t (*read_tick)(void *ud);
    int64_t (*take_image)(void *ud, void *at, uint64_t len);
    int64_t (*take_delta)(void *ud, uint32_t since, void *at, uint64_t len);
    int (*checksum)(void *ud, uint64_t *out);
    int (*apply)(void *ud, const void *at, uint64_t len);
    int (*seed)(void *ud, const void *at, uint64_t len);
    int (*load)(void *ud);
    int (*find_type)(void *ud, const char *name, net_found_t *out);
    int64_t (*read_changes)(void *ud, uint32_t since, net_changed_t *out,
        uint32_t max);
    int64_t (*list_tables)(void *ud, net_table_t *out, uint32_t max);
    int (*read_column)(void *ud, uint32_t table, uint32_t type,
        net_column_t *out);
    int (*spawn_at)(void *ud, const uint64_t *ids, uint32_t count);
    int (*write)(void *ud, const char *identity, const net_edit_t *edits,
        uint32_t count);
    int (*run)(void *ud, uint64_t step, const void *input);
    void *ud;
} net_world_t;

#endif
