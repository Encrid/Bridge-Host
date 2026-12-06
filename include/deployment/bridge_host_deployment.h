/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_DEPLOYMENT_H
    #define BRIDGE_HOST_DEPLOYMENT_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge.h"
    #include "bridge_host_manifest.h"

[[gnu::format(printf, 1, 2)]] void say_part(const char *format, ...);

[[gnu::format(printf, 1, 2)]] void say(const char *format, ...);

typedef struct deploy deploy_t;

typedef struct deploy_files deploy_files_t;

typedef struct {
    const bridge_config_t *world;
    const uint32_t *again;
    const bridge_order_t *unloads;
    uint32_t unload_count;
    uint32_t files;
    const char *const *paths;
    uint32_t path_count;
    uint32_t ignore_count;
    const char *const *ignore;
    uint32_t depth;
    uint32_t rounds;
    enum bridge_flag live;
    enum bridge_flag usage;
    uint8_t written;
    uint8_t failing;
} deploy_view_t;

typedef struct {
    manifest_t who;
    const unsigned char *bytes;
    size_t len;
    const char *path;
} deploy_module_t;

typedef struct {
    const void *ud;
    uint32_t count;
    const char *(*identity)(const void *ud, uint32_t at);
} deploy_found_t;

[[nodiscard]] deploy_t *deploy_open(const char *path, const char *copies);

[[nodiscard]] const deploy_view_t *deploy_get(const deploy_t *d);

[[nodiscard]] const char *deploy_arrive(const deploy_t *d,
    const char *backend, bool first);

[[nodiscard]] int deploy_state(const deploy_t *d, const deploy_module_t *m,
    manifest_made_t *made, bridge_artifact_t *a);

[[nodiscard]] uint32_t deploy_unfound(const deploy_t *d,
    const deploy_found_t *found);

void deploy_close(deploy_t *d);

[[nodiscard]] deploy_files_t *deploy_files_open(const char *path);

[[nodiscard]] const manifest_value_t *deploy_files_find(
    const deploy_files_t *f, const char *const *names, uint32_t depth);

[[nodiscard]] char *deploy_files_path(const deploy_files_t *f,
    const char *const *names, uint32_t depth);

[[nodiscard]] manifest_names_t deploy_files_names(const deploy_files_t *f,
    const char *const *names, uint32_t depth);

void deploy_files_close(deploy_files_t *f);

#endif
