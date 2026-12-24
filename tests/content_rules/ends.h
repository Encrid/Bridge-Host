/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef ENDS_H
    #define ENDS_H

    #include <stdint.h>

    #include "bridge_host_deployment.h"

constexpr uint32_t ENDS_SEEDS = 4096;
constexpr uint32_t ENDS_TURNS = 12;
constexpr uint32_t ENDS_LOOKS = 12;
constexpr uint32_t ENDS_FILES = 5;
constexpr uint32_t ENDS_NAMES = 3;
constexpr uint32_t ENDS_REACH = 6;
constexpr uint32_t ENDS_NONE = 255;
constexpr size_t ENDS_PATH = 1024;

enum ends_mode : uint32_t {
    ENDS_FREE,
    ENDS_LOADED,
    ENDS_REFUSED
};

enum ends_reach : uint32_t {
    REACH_GONE,
    REACH_CHANGED,
    REACH_OTHER,
    REACH_RUN,
    REACH_KEPT,
    REACH_STOPPED
};

typedef struct {
    char bytes[256];
    size_t len;
} ends_bytes_t;

typedef struct {
    ends_bytes_t has;
    uint64_t came;
    uint32_t id;
    bool there;
    bool given;
    uint8_t pad[2];
} ends_file_t;

typedef struct {
    uint64_t asked;
    enum ends_mode mode;
    uint32_t id;
    uint32_t file;
    uint32_t pad;
} ends_name_t;

typedef struct {
    uint64_t seeds[ENDS_SEEDS];
    uint64_t x;
    uint64_t now;
    uint64_t worked;
    ends_file_t files[ENDS_FILES];
    ends_name_t names[ENDS_NAMES];
    uint32_t seed_count;
    uint32_t reach[ENDS_REACH];
    uint32_t last;
    uint32_t waits;
    bool mutant;
    bool stops;
    bool ending;
    uint8_t pad[5];
    const char *cut;
    const char *fault;
    const char *scratch;
    const char *presets;
    char folder[ENDS_PATH];
    char deployment[ENDS_PATH];
} ends_t;

ends_t *ends_get(void);

uint32_t ends_pick(uint32_t below);

void ends_fail(const char *why);

bool ends_refuses(void);

ends_name_t *ends_name_of(const char *identity);

int ends_unload(void *ud, const char *identity);

void ends_forget(void *ud, const char *identity);

uint32_t ends_id_of(const char *identity);

deploy_bridge_t ends_bridge(void);

bool ends_make_place(void);

void ends_remove_place(void);

bool ends_change(void);

void ends_check_rest(void);

void ends_check_run(void);

const char *ends_check(void);

#endif
