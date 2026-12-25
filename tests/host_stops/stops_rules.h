/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef STOPS_RULES_H
    #define STOPS_RULES_H

    #include "host.h"

constexpr uint32_t STOPS_SEEDS = 4096;
constexpr uint32_t STOPS_TURNS = 8;
constexpr uint32_t STOPS_LOOKS = 8;
constexpr uint32_t STOPS_NAMES = 2;
constexpr uint32_t STOPS_VARIANTS = 11;
constexpr uint32_t STOPS_REACH = 12;
constexpr uint32_t STOPS_NONE = 255;
constexpr size_t STOPS_PATH = 1024;
constexpr uint64_t STOPS_WAIT = 90'000'000'000;

enum stops_reach : uint32_t {
    REACH_SELF,
    REACH_OTHER,
    REACH_SAME,
    REACH_REFUSED,
    REACH_REPAIRED,
    REACH_GROUP,
    REACH_PLAIN,
    REACH_ACCENT,
    REACH_JAPANESE,
    REACH_EMOJI,
    REACH_QUOTE,
    REACH_DRIVE
};

typedef struct {
    const char *identity;
    const char *build;
    const char *file;
    uint32_t name;
    uint32_t pad;
} stops_variant_t;

typedef struct {
    uint64_t seeds[STOPS_SEEDS];
    uint64_t x;
    char *bytes[STOPS_VARIANTS];
    size_t lens[STOPS_VARIANTS];
    uint32_t has[STOPS_NAMES];
    uint32_t reach[STOPS_REACH];
    uint32_t seed_count;
    uint32_t stopper;
    uint32_t said;
    bool mutant;
    bool drive;
    uint8_t pad[6];
    const char *cut;
    const char *fault;
    char **args;
    deploy_t *d;
    deploy_content_t *c;
    host_t h;
    char base[STOPS_PATH];
    char program[STOPS_PATH];
    char preset[STOPS_PATH];
    char deployment[STOPS_PATH];
    char folder[STOPS_PATH];
    char copies[STOPS_PATH];
} stops_t;

stops_t *stops_get(void);

uint32_t stops_pick(uint32_t below);

void stops_fail(const char *why);

const stops_variant_t *stops_variant(uint32_t at);

uint32_t stops_name_of(const char *identity);

bool stops_read_modules(void);

void stops_drop_modules(void);

bool stops_make_folders(void);

bool stops_make_place(void);

void stops_check_local(void);

void stops_check_program(void);

bool stops_shut(const char *path, void **shut);

void stops_unshut(void *shut);

void stops_remove_place(void);

void stops_put(uint32_t name, uint32_t variant);

void stops_change(void);

bool stops_open(void);

void stops_close(void);

uint32_t stops_get_running(uint32_t name);

deploy_bridge_t stops_bridge(void);

void stops_compare(void);

const char *stops_check(void);

#endif
