/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_INSPECTOR_H
    #define BRIDGE_HOST_INSPECTOR_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge.h"
    #include "bridge_abi.h"

constexpr uint32_t INSPECTOR_NO_SLOT = UINT32_MAX;
constexpr uint32_t INSPECTOR_NAME_MOST = 127;
constexpr uint32_t INSPECTOR_FAULT_MOST = 192;

typedef struct {
    uint32_t (*find)(void *ud, const char *name, uint32_t len);
    void *ud;
} inspector_names_t;

typedef struct {
    uint32_t column;
    char text[INSPECTOR_FAULT_MOST];
} inspector_fault_t;

typedef struct {
    const inspector_names_t *names;
    bridge_term_t *terms;
    uint32_t most;
    uint32_t count;
    inspector_fault_t fault;
} inspector_query_t;

[[nodiscard]] int inspector_compile(const char *text, inspector_query_t *q);

constexpr int32_t INSPECTOR_PARSE_ERROR = -32700;
constexpr int32_t INSPECTOR_INVALID_REQUEST = -32600;
constexpr int32_t INSPECTOR_NO_METHOD = -32601;
constexpr int32_t INSPECTOR_INVALID_PARAMS = -32602;
constexpr int32_t INSPECTOR_INTERNAL = -32603;
constexpr int32_t INSPECTOR_SOURCE_REFUSED = -32000;
constexpr int32_t INSPECTOR_SKIPPED = -32001;
constexpr int32_t INSPECTOR_LIMIT = -32002;
constexpr uint32_t INSPECTOR_WHY_MOST = 160;

typedef struct {
    int (*list_modules)(void *ud, bridge_module_info_t *out, int max);
    int (*profile)(void *ud, bridge_profile_row_t *out, int max);
    int (*usage)(void *ud, bridge_budget_t *used, bridge_budget_t *most);
    int (*module_usage)(void *ud, bridge_module_usage_row_t *out, int max);
    int (*count_types)(void *ud);
    int64_t (*describe)(void *ud, const char *name, uint32_t index,
        bridge_buffer_t out);
    int (*list_tables)(void *ud, bridge_table_row_t *out, int max);
    int (*table_types)(void *ud, uint32_t table, uint32_t *out, int max);
    int (*read_column)(void *ud, uint32_t table, uint32_t type,
        bridge_column_t *out);
    int (*read_cells)(void *ud, uint32_t type, bridge_cell_t *out, int max);
    int64_t (*read_list)(void *ud, bridge_list_ref_t ref, const void **items,
        uint32_t *room);
    int (*read_messages)(void *ud, uint32_t type, void *out, uint32_t len);
    int (*write)(void *ud, const char *identity, const bridge_edit_t *edits,
        uint32_t count);
    int (*spawn)(void *ud, const char *identity, uint64_t *ids,
        uint32_t count);
    int (*list_systems)(void *ud, bridge_system_row_t *out, int max);
    int (*system_terms)(void *ud, uint32_t system, bridge_system_term_t *out,
        int max);
    int (*system_after)(void *ud, uint32_t system, uint32_t *out, int max);
    int (*match)(void *ud, const bridge_match_t *query, uint64_t *out,
        int max);
    int (*read_value)(void *ud, uint64_t id, uint32_t type,
        bridge_buffer_t out);
    int (*set_system)(void *ud, uint32_t system, bool on);
    int (*system_on)(void *ud, uint32_t system);
    int64_t (*read_tick)(void *ud);
    int (*read_changes)(void *ud, uint32_t since, bridge_changed_t *out,
        int max);
    void *ud;
} inspector_source_t;

typedef struct {
    const inspector_source_t *source;
    uint32_t tokens;
    uint32_t rows;
    uint32_t page;
    uint32_t bytes;
    uint32_t room;
    uint32_t describe;
    const char *identity;
} inspector_config_t;

typedef struct inspector inspector_t;

[[nodiscard]] inspector_t *inspector_open(const inspector_config_t *c,
    char *why);

size_t inspector_answer(inspector_t *in, const char *request, size_t len,
    const char **answer);

void inspector_close(inspector_t *in);

constexpr size_t INSPECTOR_HEAD_MOST = 8192;
constexpr int INSPECTOR_HTTP_MORE = 1;

typedef struct {
    size_t body;
    size_t body_len;
    int status;
    uint32_t pad;
} inspector_http_t;

[[nodiscard]] int inspector_http_read(const char *bytes, size_t len,
    size_t body_most, inspector_http_t *h);

[[nodiscard]] bool inspector_http_is_host(const char *head, size_t len,
    const uint8_t *address);

size_t inspector_http_write_head(int status, size_t body_len, char *out,
    size_t cap);

#endif
