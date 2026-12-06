/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_DEPLOY_H
    #define BRIDGE_HOST_DEPLOY_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #include "bridge.h"
    #include "bridge_host_deployment.h"
    #include "bridge_host_manifest.h"
    #include "config.h"
    #include "file_bytes.h"
    #include "host_alloc.h"
    #include "os.h"
    #include "say.h"

enum arrive : uint8_t {
    ARRIVE_UNSTATED,
    ARRIVE_ASK,
    ARRIVE_LOAD,
    ARRIVE_LEAVE
};

enum order_kind : uint8_t {
    ORDER_SYSTEMS,
    ORDER_UNLOADS
};

typedef struct {
    bridge_order_t *pairs;
    uint32_t count;
} pairs_t;

typedef struct {
    const keyed_t *key;
    const char *const *two;
} pair_asked_t;

typedef struct {
    manifest_t who;
    char *bytes;
    size_t len;
} handed_t;

typedef struct {
    const char *name;
    char *library;
    enum arrive start;
    enum arrive arrive;
    bridge_setting_t *settings;
} held_t;

struct deploy {
    config_t config;
    deployment_t d;
    const char **phases;
    uint32_t phase_count;
    uint32_t *again;
    held_t *held;
    char *copies;
    bridge_backend_t *backends;
    uint32_t backend_count;
    pairs_t orders[2];
    char **paths;
    uint32_t path_count;
    char **ignore;
    uint32_t ignore_count;
    bridge_config_t world;
    deploy_view_t view;
};

struct deploy_files {
    config_t config;
};

typedef struct {
    manifest_made_t lib;
} made_t;

typedef struct {
    const config_t *config;
    const handed_t *of;
    const char *prefix;
    bool show;
    made_t *made;
} stating_t;

[[nodiscard]] bool config_world(deploy_t *dp);

[[nodiscard]] bool config_again(deploy_t *dp);

extern const keyed_t ORDER_KEYS[];

[[nodiscard]] bool config_order(deploy_t *dp);

[[nodiscard]] bool config_states_pair(const cfile_t *f, const void *asked,
    said_t *said);

[[nodiscard]] bool config_cycle(deploy_t *dp);

[[nodiscard]] bool config_backends(deploy_t *dp);

[[nodiscard]] bool config_backend_settings(deploy_t *dp, uint32_t at);

[[nodiscard]] const held_t *get_held(const deploy_t *dp, const char *name);

[[nodiscard]] bool config_content(deploy_t *dp);

[[nodiscard]] int config_load(const deploy_t *dp, const char *identity,
    const char *prefix);

[[nodiscard]] uint32_t config_unfound(const deploy_t *dp,
    const deploy_found_t *found);

[[nodiscard]] bool deploy_read(deploy_t *dp, const char *name);

[[nodiscard]] bool deploy_finish(deploy_t *dp, char *copies);

void deploy_free(deploy_t *dp);

[[nodiscard]] bool state_found(const stating_t *s,
    bridge_module_config_t *cfg);

[[nodiscard]] const value_t *state_find_key(const stating_t *s,
    const char *name);

[[nodiscard]] bool state_parse(void *ud, const char *raw, value_t *v);

[[nodiscard]] int state_find(void *ud, const char *const *names,
    uint32_t depth, manifest_found_t *found);

[[nodiscard]] int state_find_grant(const stating_t *s, const char *name,
    manifest_found_t *found);

[[nodiscard]] uint32_t state_phases(void *ud, const char ***names);

[[nodiscard]] uint32_t state_undeclared(void *ud, const char *const *names,
    uint32_t count);

void state_tell(void *ud, const manifest_told_t *told);

[[nodiscard]] bool state_is_setting(const entry_t *e,
    const char *const *two);

[[nodiscard]] bool state_states_setting(const cfile_t *f, const void *asked,
    said_t *said);

[[nodiscard]] bool state_is_path(const config_t *c, const said_t *said);

[[nodiscard]] const char *state_keep_prefix(made_t *m, const char *what,
    const char *path, const char *who);

[[nodiscard]] void *state_keep(const stating_t *s, void *block);

void state_free(made_t *m);

#endif
