/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef BRIDGE_HOST_HOST_H
    #define BRIDGE_HOST_HOST_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #include "bridge.h"
    #include "bridge_abi.h"
    #include "deploy.h"

enum replaced : uint8_t {
    REPLACED,
    REPLACE_REFUSED,
    REPLACE_NOT_HOT,
    REPLACE_KEPT
};

enum look_kind : uint8_t {
    LOOK_FIRST,
    LOOK_NOTICES,
    LOOK_ALL
};

typedef struct {
    int failed;
    int said;
} counts_t;

typedef struct {
    char *path;
    uint64_t mark;
    handed_t *of;
    uint32_t at;
    bool loaded;
    bool seen;
    bool unread;
} file_t;

typedef struct {
    deploy_t dp;
    bool ended;
    int round;
    os_watch_t **watches;
    bridge_world_t *w;
    file_t *files;
    file_t **found;
    bool looked;
    bool full;
    counts_t counts;
} host_t;

typedef struct {
    file_t **found;
    int count;
    int did;
    uint32_t whole;
    bool full;
} look_t;

typedef struct {
    host_t *h;
    look_t *lk;
    uint32_t at;
} seeing_t;

typedef void see_fn(void *ud, const char *path, os_folder_t *in,
    const char *name);

typedef struct {
    host_t *h;
    see_fn *see;
    void *ud;
} walk_t;

typedef struct {
    char *name;
    bool is_folder;
} listed_t;

typedef struct {
    listed_t *items;
    uint32_t count;
} listing_t;

[[nodiscard]] bool is_ignored(host_t *h, const char *path);

[[nodiscard]] char *join_path(const char *path, const char *name);

[[nodiscard]] int walk_path(host_t *h, uint32_t at, see_fn *see,
    void *ud);

[[nodiscard]] bool walk_name(const char *path, see_fn *see, void *ud);

[[nodiscard]] bool list_folder(os_folder_t *in, listing_t *l);

void free_listing(listing_t *l);

[[nodiscard]] int show_config(host_t *h, bool taken);

void show_module(void *ud, const char *path, os_folder_t *in,
    const char *name);

[[nodiscard]] char *state_path(const char *name, const char *leaf);

[[nodiscard]] bool take_lock(const char *name, os_lock_t **lock);

[[nodiscard]] int host_go(host_t *h, char *named, bool show);

void host_free(host_t *h);

[[nodiscard]] int run(host_t *h);

[[nodiscard]] int run_phase(host_t *h, uint32_t p);

void say_end(const host_t *h);

[[nodiscard]] uint32_t host_unfound(const host_t *h);

void host_unload_all(host_t *h);

void see_file(void *ud, const char *path, os_folder_t *in,
    const char *name);

[[nodiscard]] int read_path(host_t *h, seeing_t *s);

[[nodiscard]] int look(host_t *h, enum look_kind kind);

[[nodiscard]] int look_path(host_t *h, enum look_kind kind, seeing_t *s);

void retry_unread(host_t *h, seeing_t *s);

void stop_watches(host_t *h);

[[nodiscard]] file_t *find_file(host_t *h, const char *path);

[[nodiscard]] bool keep_path(file_t *f, const char *path);

void drop_gone(host_t *h, look_t *lk);

[[nodiscard]] bool meet(host_t *h, file_t *f, const char *path,
    handed_t *now);

[[nodiscard]] bool may_arrive(const file_t *f, const held_t *held,
    bool first);

void load_found(host_t *h, file_t *f, bool first);

[[nodiscard]] bool make_artifact(const stating_t *s, const file_t *f,
    bridge_artifact_t *a);

#endif
