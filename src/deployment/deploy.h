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
    bridge_range_t *ranges;
    uint32_t range_count;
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

enum replaced : uint8_t {
    REPLACED,
    REPLACE_REFUSED,
    REPLACE_NOT_HOT,
    REPLACE_KEPT
};

typedef struct {
    os_watch_t *w;
    bool file;
    bool unread;
    bool read;
    bool missing;
    bool shut;
    bool told;
    bool lost;
} watch_t;

typedef struct {
    char *path;
    uint64_t mark;
    uint64_t asked;
    uint64_t until;
    handed_t *of;
    handed_t *next;
    uint32_t at;
    bool loaded;
    bool seen;
    bool unread;
    bool found;
    bool refused;
    bool left;
    bool gone;
} file_t;

struct deploy_content {
    deploy_t *dp;
    deploy_bridge_t bridge;
    file_t *files;
    file_t **found;
    watch_t *watches;
    uint64_t changed_at;
    uint64_t worked;
    bool full;
    bool unstarted;
    int failed;
};

typedef struct deploy_content content_t;

typedef struct {
    int did;
    uint32_t whole;
    bool full;
} look_t;

typedef struct {
    content_t *c;
    look_t *lk;
    uint32_t at;
} seeing_t;

typedef void see_fn(void *ud, const char *path, os_folder_t *in,
    const char *name);

typedef struct {
    content_t *c;
    see_fn *see;
    void *ud;
    uint32_t at;
} walk_t;

typedef struct {
    char *name;
    bool is_folder;
} listed_t;

typedef struct {
    listed_t *items;
    uint32_t count;
} listing_t;

typedef struct {
    const void *ud;
    uint32_t count;
    const char *(*identity)(const void *ud, uint32_t at);
} deploy_found_t;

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

[[nodiscard]] bool config_ranges(deploy_t *dp);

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

[[nodiscard]] bool content_init(content_t *c, deploy_t *dp);

void content_free(content_t *c);

[[nodiscard]] bool is_ignored(content_t *c, const char *path);

[[nodiscard]] char *join_path(const char *path, const char *name);

[[nodiscard]] int walk_path(content_t *c, uint32_t at, see_fn *see,
    void *ud);

[[nodiscard]] bool walk_name(const char *path, see_fn *see, void *ud);

[[nodiscard]] int walk_file(content_t *c, uint32_t at, see_fn *see,
    void *ud);

[[nodiscard]] bool list_folder(os_folder_t *in, listing_t *l);

void free_listing(listing_t *l);

[[nodiscard]] uint32_t content_unfound(const content_t *c);

void content_unload_all(content_t *c);

void see_file(void *ud, const char *path, os_folder_t *in,
    const char *name);

[[nodiscard]] int read_path(content_t *c, seeing_t *s);

[[nodiscard]] int look(content_t *c, enum deploy_look kind);

[[nodiscard]] int look_path(content_t *c, enum deploy_look kind,
    seeing_t *s);

[[nodiscard]] int content_take_left(content_t *c);

[[nodiscard]] enum deploy_look content_start_look(const content_t *c,
    enum deploy_look kind);

[[nodiscard]] bool content_is_unread(int read);

[[nodiscard]] bool content_is_gone(const file_t *f, uint32_t at);

[[nodiscard]] bool content_is_missing(content_t *c, file_t *f);

void content_note_seen(file_t *f, uint32_t at);

void content_keep(content_t *c, uint32_t at, const char *folder);

[[nodiscard]] int content_take_found(content_t *c);

void retry_unread(content_t *c, seeing_t *s);

void stop_watches(content_t *c);

[[nodiscard]] file_t *find_file(content_t *c, const char *path);

[[nodiscard]] bool keep_path(file_t *f, const char *path);

bool content_drop(content_t *c, file_t *f);

void content_undo(file_t *f);

void drop_gone(content_t *c, look_t *lk, uint32_t at);

[[nodiscard]] bool content_has_name(const file_t *f, const char *who);

void content_forget(content_t *c, file_t *f);

void content_forget_name(content_t *c, const char *who);

[[nodiscard]] bool content_unload(content_t *c, file_t *f);

[[nodiscard]] int content_unload_gone(content_t *c, int did);

void content_give(content_t *c, file_t *f, const bridge_artifact_t *a);

void content_wake(content_t *c, const char *who);

[[nodiscard]] bool meet(content_t *c, file_t *f, const char *path,
    handed_t *now);

[[nodiscard]] bool may_arrive(const content_t *c, const file_t *f,
    const held_t *held, bool first);

void load_found(content_t *c, file_t *f, bool first);

void hold_change(content_t *c, file_t *f, handed_t *now);

[[nodiscard]] int reload_held(content_t *c);

[[nodiscard]] bool make_artifact(const stating_t *s, const file_t *f,
    bridge_artifact_t *a);

#endif
