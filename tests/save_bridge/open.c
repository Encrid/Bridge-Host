/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "bridge.h"

static void say_record(void *, const bridge_record_t *r)
{
    if (r->level <= BRIDGE_LOG_WARN)
        printf("record: %.*s\n", (int)r->len, r->text);
}

static const bridge_range_t RANGES[] = {
    { nullptr, BRIDGE_SAVE_RANGE, 16 }
};

static bridge_config_t make_config(bridge_save_t *b)
{
    bridge_budget_t budget = { .entities = 4096, .tables = 16, .types = 16,
        .systems = 16, .terms = 8, .modules = 4, .persistent = 1 << 16,
        .columns = 1 << 20, .sparse_sets = 2,
        .direct_indexed = 2, .references = BRIDGE_NONE,
        .heap = 65536, .messages = BRIDGE_NONE };

    b->settings[0] = (bridge_setting_t){ "copies", BRIDGE_STRING, {},
        { .s = b->copies } };
    b->backends[0] = (bridge_backend_t){ .name = "native",
        .library = b->backend, .settings = b->settings, .setting_count = 1 };
    b->phases[0] = "update";
    return ((bridge_config_t){ .abi = BRIDGE_HOST_ABI,
        .backends = b->backends, .backend_count = 1, .phases = b->phases,
        .phase_count = 1, .threads = 1, .budget = budget, .ranges = RANGES,
        .range_count = 1,
        .profile = BRIDGE_FALSE, .validate = BRIDGE_FALSE,
        .track_changes = b->track ? BRIDGE_TRUE : BRIDGE_FALSE,
        .observer_passes = 1, .stack = 1 << 20, .table_growth = 150,
        .table_hash_fill = 50, .table_retry = 50, .table_keep = 1,
        .failure_gap = 1000 });
}

bridge_artifact_t bridge_save_artifact(const char *module,
    const char *identity)
{
    bridge_artifact_t a = { .backend = "native", .path = module };

    a.cfg = (bridge_module_config_t){ .identity = identity,
        .abi = BRIDGE_ABI, .reloadable = BRIDGE_FALSE,
        .hot_reload = BRIDGE_FALSE, .pinned = BRIDGE_FALSE,
        .on_error = BRIDGE_SKIP, .max_system_failures = 3,
        .element_limit = BRIDGE_NO_LIMIT, .work_limit = BRIDGE_NO_LIMIT,
        .memory_limit = BRIDGE_NO_LIMIT, .init_timeout = BRIDGE_NO_LIMIT,
        .reload_timeout = BRIDGE_NO_LIMIT, .shutdown_timeout = BRIDGE_NO_LIMIT,
        .scratch = 64 << 10, .log_ring = 64 * 24, .spans = 16 << 10,
        .log_level = BRIDGE_INFO, .spawns = 1,
        .persistent = 4096, .changes = 1 << 20,
        .loss_count = BRIDGE_NONE, .config = BRIDGE_NO_CONFIG };
    return (a);
}

bridge_world_t *bridge_save_open(bridge_save_t *b, const char *module)
{
    bridge_config_t cfg = make_config(b);
    bridge_artifact_t a = bridge_save_artifact(module, BRIDGE_SAVE_OWNER);
    bridge_world_t *w = bridge_create(&cfg, say_record, nullptr);

    if (!w)
        printf("bridge_create refused\n");
    if (w && bridge_load(w, &a)) {
        printf("bridge_load refused %s\n", module);
        (void)bridge_destroy(w);
        w = nullptr;
    }
    return (w);
}
