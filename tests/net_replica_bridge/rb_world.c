/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rb.h"

static void say_record(void *, const bridge_record_t *r)
{
    if (r->level <= BRIDGE_LOG_WARN)
        printf("record: %.*s\n", (int)r->len, r->text);
}

static bridge_config_t make_config(rb_world_t *one, uint32_t ranges)
{
    const bridge_budget_t budget = { .entities = 4096, .tables = RB_TABLES,
        .types = 16, .systems = 16, .terms = 8, .modules = 4,
        .persistent = 1 << 16, .columns = 1 << 20, .sparse_sets = 2,
        .direct_indexed = 2, .references = BRIDGE_NONE, .heap = 65536,
        .messages = BRIDGE_NONE };

    return ((bridge_config_t){ .abi = BRIDGE_HOST_ABI,
        .backends = one->backends, .backend_count = 1,
        .phases = one->phases, .phase_count = 1, .threads = 1,
        .budget = budget, .profile = BRIDGE_FALSE,
        .validate = BRIDGE_FALSE, .track_changes = BRIDGE_TRUE,
        .observer_passes = 1, .stack = 1 << 20, .table_growth = 150,
        .table_hash_fill = 50, .table_retry = 50, .table_keep = 1,
        .failure_gap = 1000, .ranges = one->ranges, .range_count = ranges });
}

static int load(rb_world_t *one, const char *path, const char *identity,
    uint8_t grant)
{
    static const char *const GRANTS[] = { "net:grow_t" };
    bridge_artifact_t a = { .backend = "native", .path = path };

    a.cfg = (bridge_module_config_t){ .identity = identity,
        .abi = BRIDGE_ABI, .reloadable = BRIDGE_FALSE,
        .hot_reload = BRIDGE_FALSE, .pinned = BRIDGE_FALSE,
        .on_error = BRIDGE_SKIP, .max_system_failures = 3,
        .element_limit = BRIDGE_NO_LIMIT, .work_limit = BRIDGE_NO_LIMIT,
        .memory_limit = BRIDGE_NO_LIMIT, .init_timeout = BRIDGE_NO_LIMIT,
        .reload_timeout = BRIDGE_NO_LIMIT, .shutdown_timeout = BRIDGE_NO_LIMIT,
        .scratch = 64 << 10, .log_ring = 64 * 24, .spans = 16 << 10,
        .log_level = BRIDGE_INFO, .spawns = 4, .split = 1,
        .persistent = 4096, .changes = 1 << 20,
        .loss_count = BRIDGE_NONE, .config = BRIDGE_NO_CONFIG };
    a.cfg.read = GRANTS;
    a.cfg.read_count = grant == 1;
    a.cfg.write = GRANTS;
    a.cfg.write_count = grant == 2;
    return (bridge_load(one->w, &a));
}

bool rb_open_world(rb_t *rb, rb_world_t *one, const char *module)
{
    bridge_config_t cfg = {};
    const uint32_t ranges = module || !rb->norange;

    one->settings[0] = (bridge_setting_t){ "copies", BRIDGE_STRING, {},
        { .s = rb->copies } };
    one->backends[0] = (bridge_backend_t){ .name = "native",
        .library = rb->backend, .settings = one->settings,
        .setting_count = 1 };
    one->phases[0] = "update";
    one->ranges[0] = (bridge_range_t){ module, rb->first, RB_COUNT };
    cfg = make_config(one, ranges);
    one->w = bridge_create(&cfg, say_record, nullptr);
    if (!one->w || load(one, rb->module, RB_MODULE, 0)
        || (!module && rb->grant && load(one, rb->look, RB_LOOK, rb->grant))) {
        printf("open of a world refused\n");
        return (false);
    }
    return (true);
}

bool rb_option(rb_t *rb, const char *word)
{
    rb->norange |= !strcmp(word, "norange");
    rb->predict |= !strcmp(word, "predict");
    rb->grant = !strcmp(word, "read") ? 1 : rb->grant;
    rb->grant = !strcmp(word, "write") ? 2 : rb->grant;
    rb->first = strcmp(word, "low") ? rb->first : 1;
    return (!strcmp(word, "norange") || !strcmp(word, "predict")
        || !strcmp(word, "low") || !strcmp(word, "read")
        || !strcmp(word, "write"));
}
