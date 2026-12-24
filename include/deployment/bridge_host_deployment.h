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

typedef struct deploy_content deploy_content_t;

enum deploy_look : uint8_t {
    DEPLOY_LOOK_FIRST,
    DEPLOY_LOOK_NOTICES,
    DEPLOY_LOOK_ALL
};

typedef struct {
    int (*load)(void *ud, const bridge_artifact_t *a);
    int (*reload)(void *ud, const bridge_artifact_t *artifacts,
        uint32_t count);
    int (*unload)(void *ud, const char *identity);
    void (*forget)(void *ud, const char *identity);
    bool (*ask)(void *ud, const char *identity, const char *backend,
        const char *path);
    void *ud;
} deploy_bridge_t;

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

[[nodiscard]] deploy_t *deploy_open(const char *path, const char *copies);

[[nodiscard]] const deploy_view_t *deploy_get(const deploy_t *d);

void deploy_close(deploy_t *d);

[[nodiscard]] deploy_content_t *deploy_content_open(deploy_t *d,
    const deploy_bridge_t *bridge);

[[nodiscard]] int deploy_content_look(deploy_content_t *c,
    enum deploy_look kind);

[[nodiscard]] int deploy_content_failed(const deploy_content_t *c);

void deploy_content_unload(deploy_content_t *c);

void deploy_content_close(deploy_content_t *c);

[[nodiscard]] deploy_files_t *deploy_files_open(const char *path);

[[nodiscard]] const manifest_value_t *deploy_files_find(
    const deploy_files_t *f, const char *const *names, uint32_t depth);

[[nodiscard]] char *deploy_files_path(const deploy_files_t *f,
    const char *const *names, uint32_t depth);

[[nodiscard]] manifest_names_t deploy_files_names(const deploy_files_t *f,
    const char *const *names, uint32_t depth);

void deploy_files_close(deploy_files_t *f);

#endif
