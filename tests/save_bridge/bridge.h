/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef SAVE_BRIDGE_H
    #define SAVE_BRIDGE_H

    #include "fake.h"

constexpr uint32_t BRIDGE_SAVE_ROOM = 4096;
constexpr uint32_t BRIDGE_SAVE_PATH = 512;
constexpr uint32_t BRIDGE_SAVE_RANGE = 1000;
constexpr char BRIDGE_SAVE_OWNER[] = "save:nsave@1.0.0";
constexpr char BRIDGE_SAVE_SPY[] = "spy:nsave@1.0.0";
constexpr uint64_t BRIDGE_SAVE_FIRST = (1ULL << 32) | BRIDGE_SAVE_RANGE;

typedef struct {
    const save_source_t *s;
    uint64_t id;
    uint32_t type;
    uint32_t pad;
} print_t;

typedef struct {
    const char *backend;
    const char *copies;
    char from[BRIDGE_SAVE_PATH];
    char into[BRIDGE_SAVE_PATH];
    const char *const *losses;
    uint32_t loss_count;
    enum save_ids ids;
    bridge_backend_t backends[1];
    bridge_setting_t settings[1];
    const char *phases[1];
    uint8_t bytes[BRIDGE_SAVE_ROOM];
    size_t len;
    bool twice;
    uint8_t grants;
    uint8_t pad[6];
} bridge_save_t;

bridge_world_t *bridge_save_open(bridge_save_t *b, const char *module);

bridge_artifact_t bridge_save_artifact(const char *module,
    const char *identity);

bool bridge_save_spy(const bridge_save_t *b, bridge_world_t *w);

int bridge_save_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out);

int bridge_save_cells(void *ud, uint32_t type, bridge_cell_t *out, int max);

int64_t bridge_save_list(void *ud, bridge_list_ref_t ref, const void **items,
    uint32_t *room);

save_reads_t bridge_save_reads(bridge_world_t *w);

save_writes_t bridge_save_writes(bridge_world_t *w, const char *identity);

bool bridge_save_fill(bridge_world_t *w);

int bridge_save_messages(void *ud, uint32_t type, void *out, uint32_t len);

int bridge_save_systems(void *ud, bridge_system_row_t *out, int max);

int bridge_save_terms(void *ud, uint32_t system, bridge_system_term_t *out,
    int max);

int bridge_save_after(void *ud, uint32_t system, uint32_t *out, int max);

int bridge_save_usage(void *ud, bridge_budget_t *used, bridge_budget_t *most);

int bridge_save_inspect(bridge_save_t *b, const char *request);

int bridge_save_spawn_at(void *ud, const uint64_t *ids, uint32_t count);

bool bridge_save_read(bridge_save_t *b, const char *path);

void bridge_save_forge(bridge_save_t *b);

void bridge_save_print(bridge_world_t *w);

int bridge_save_load(bridge_world_t *w, const save_load_config_t *c,
    const char *identity);

#endif
