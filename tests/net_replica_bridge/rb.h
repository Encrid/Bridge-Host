/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_REPLICA_BRIDGE_H
    #define TEST_NET_REPLICA_BRIDGE_H

    #include "bridge.h"
    #include "bridge_abi.h"
    #include "bridge_host_net_replication.h"

constexpr uint32_t RB_PATH = 512;
constexpr char RB_MODULE[] = "net:ngrow@1.0.0";
constexpr char RB_LOOK[] = "look:nlook@1.0.0";
constexpr uint32_t RB_FIRST = 1024;
constexpr uint32_t RB_COUNT = 1024;
constexpr uint32_t RB_BOX = 64;
constexpr uint32_t RB_BYTES = 1500;
constexpr uint32_t RB_TABLES = 16;

static_assert(sizeof(net_table_t) == sizeof(bridge_table_row_t));
static_assert(sizeof(net_column_t) == sizeof(bridge_column_t));
static_assert(sizeof(net_changed_t) == sizeof(bridge_changed_t));
static_assert(sizeof(net_edit_t) == sizeof(bridge_edit_t));
static_assert(NET_EDIT_ATTACH == BRIDGE_EDIT_ATTACH);
static_assert(NET_EDIT_DESTROY == BRIDGE_EDIT_DESTROY);

typedef struct {
    uint8_t bytes[RB_BYTES];
    size_t len;
} rb_note_t;

typedef struct {
    rb_note_t notes[RB_BOX];
    uint32_t n;
    uint32_t pad;
} rb_box_t;

typedef struct {
    rb_box_t *in;
    rb_box_t *out;
} rb_end_t;

typedef struct {
    bridge_world_t *w;
    bridge_backend_t backends[1];
    bridge_setting_t settings[1];
    bridge_range_t ranges[1];
    const char *phases[1];
} rb_world_t;

typedef struct {
    rb_world_t server;
    rb_world_t client;
    rb_box_t to_client;
    rb_box_t to_server;
    rb_end_t ends[2];
    net_server_t *s;
    net_client_t *c;
    net_chain_t *chain;
    net_field_t field;
    net_type_t type;
    const char *backend;
    const char *copies;
    char module[RB_PATH];
    char look[RB_PATH];
    uint64_t step;
    uint64_t now;
    uint32_t first;
    bool norange;
    bool predict;
    uint8_t grant;
    uint8_t pad[1];
} rb_t;

bool rb_open_world(rb_t *rb, rb_world_t *one, const char *module);

bool rb_option(rb_t *rb, const char *word);

net_world_t rb_calls(bridge_world_t *w);

net_transport_t rb_end(rb_end_t *e);

bool rb_open(rb_t *rb);

void rb_close(rb_t *rb);

int64_t rb_read_tick(void *ud);

int64_t rb_take_image(void *ud, void *at, uint64_t len);

int64_t rb_take_delta(void *ud, uint32_t since, void *at, uint64_t len);

int rb_checksum(void *ud, uint64_t *out);

int rb_apply(void *ud, const void *at, uint64_t len);

int rb_write(void *ud, const char *identity, const net_edit_t *edits,
    uint32_t count);

int rb_spawn_at(void *ud, const uint64_t *ids, uint32_t count);

int rb_run(void *ud, uint64_t step, const void *input);

void rb_show(const rb_t *rb, bridge_world_t *w, const char *who);

void rb_edit(rb_t *rb, uint32_t kind, uint32_t k, uint32_t n);

#endif
