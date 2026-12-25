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
    #include "bridge_host_inspector_serve.h"
    #include "deploy.h"

constexpr uintptr_t HOST_UNKNOWN = UINTPTR_MAX;
constexpr int HOST_LINE = 3 * 32768;
constexpr int HOST_ARGS = 16384;

typedef struct {
    int failed;
    int said;
} counts_t;

typedef struct {
    deploy_t dp;
    content_t ct;
    bool ended;
    uint64_t round;
    bridge_world_t *w;
    bool looked;
    counts_t counts;
    inspector_t *in;
    inspector_server_t *serve;
} host_t;

[[nodiscard]] int show_config(host_t *h, bool taken);

void show_module(void *ud, const char *path, os_folder_t *in,
    const char *name);

[[nodiscard]] char *state_path(const char *name, const char *leaf);

[[nodiscard]] bool take_lock(const char *name, os_lock_t **lock);

[[nodiscard]] char **host_take_args(int *count, char **argv);

[[nodiscard]] int host_go(host_t *h, char *named, bool show);

void host_free(host_t *h);

[[nodiscard]] int run(host_t *h);

[[nodiscard]] bool host_has_rounds(uint32_t rounds, uint64_t ran);

[[nodiscard]] int run_phase(host_t *h, uint32_t p);

void say_end(const host_t *h);

[[nodiscard]] bool host_inspect_open(host_t *h);

void host_inspect_close(host_t *h);

[[nodiscard]] bool host_ask(void *ud, const char *identity,
    const char *backend, const char *path);

[[nodiscard]] uintptr_t host_find_module(const host_t *h,
    const char *identity);

[[nodiscard]] bool host_is_placed(const host_t *h, const char *identity,
    uintptr_t was);

[[nodiscard]] int host_load(void *ud, const bridge_artifact_t *a);

[[nodiscard]] int host_reload(void *ud, const bridge_artifact_t *artifacts,
    uint32_t count);

[[nodiscard]] int host_unload(void *ud, const char *identity);

#endif
