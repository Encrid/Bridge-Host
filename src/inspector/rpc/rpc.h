/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef RPC_H
    #define RPC_H

    #include "bridge_host_inspector.h"
    #include "json.h"

constexpr uint32_t RPC_TOKENS_LEAST = 16;
constexpr uint32_t RPC_PAGE_DEFAULT = 64;
constexpr uint32_t RPC_BYTES_DEFAULT = 65'536;
constexpr uint32_t RPC_ROOM_DEFAULT = 65'536;
constexpr uint32_t RPC_DESCRIBE_DEFAULT = 16'384;

struct inspector {
    inspector_source_t source;
    const char *identity;
    json_token_t *tokens;
    void *rows;
    uint32_t *places;
    uint8_t *described;
    uint32_t tokens_most;
    uint32_t rows_most;
    uint32_t page;
    uint32_t bytes;
    uint32_t room;
    uint32_t describe;
    uint32_t describe_most;
    uint32_t pad;
    char fault[INSPECTOR_FAULT_MOST];
};

typedef struct {
    inspector_t *in;
    const json_reader_t *r;
    json_writer_t *w;
    int32_t id;
    int32_t params;
    const char *error;
} rpc_call_t;

typedef struct {
    uint32_t from;
    uint32_t most;
    uint32_t count;
    uint32_t size;
} rpc_page_t;

typedef void (*rpc_put_row_t)(json_writer_t *w, const void *row, bool first);

typedef int32_t (*rpc_run_t)(rpc_call_t *call);

typedef struct {
    const char *name;
    rpc_run_t run;
} rpc_method_t;

rpc_run_t rpc_find_method(const rpc_call_t *call);

int32_t rpc_refuse(rpc_call_t *call, int32_t code, const char *why);

int32_t rpc_refuse_limit(rpc_call_t *call, const char *what,
    const uint64_t counts[2], const char *setting);

int32_t rpc_refuse_past(rpc_call_t *call, const char *what, uint64_t most,
    const char *setting);

int32_t rpc_refuse_rows(rpc_call_t *call, const char *what, uint64_t count);

int32_t rpc_refuse_describe(rpc_call_t *call, uint64_t need);

int32_t rpc_read_request(rpc_call_t *call, json_reader_t *r, size_t len);

int32_t rpc_get_page(rpc_call_t *call, rpc_page_t *page);

int32_t rpc_put_rows(rpc_call_t *call, const rpc_page_t *page,
    rpc_put_row_t put);

void rpc_put_budget(json_writer_t *w, const char *name,
    const bridge_budget_t *b);

void rpc_put_next(rpc_call_t *call, const rpc_page_t *page);

int32_t rpc_run_usage(rpc_call_t *call);

rpc_run_t world_find_method(const rpc_call_t *call, int32_t method);

int32_t world_run_types(rpc_call_t *call);

int32_t world_run_type(rpc_call_t *call);

int32_t world_run_entities(rpc_call_t *call);

int32_t world_run_tables(rpc_call_t *call);

int32_t world_run_watch(rpc_call_t *call);

int32_t world_run_entity(rpc_call_t *call);

int32_t world_run_messages(rpc_call_t *call);

int32_t world_run_send(rpc_call_t *call);

int32_t world_run_systems(rpc_call_t *call);

int32_t world_run_observers(rpc_call_t *call);

int32_t world_run_system(rpc_call_t *call);

int32_t world_run_attach(rpc_call_t *call);

int32_t world_run_detach(rpc_call_t *call);

int32_t world_run_destroy(rpc_call_t *call);

int32_t world_run_spawn(rpc_call_t *call);

int32_t world_run_set(rpc_call_t *call);

int32_t world_run_query(rpc_call_t *call);

int32_t world_run_value(rpc_call_t *call);

int32_t world_run_switch(rpc_call_t *call);

#endif
