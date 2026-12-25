/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef ENDS_H
    #define ENDS_H

    #include <stdint.h>

    #include "bridge_host_deployment.h"
    #include "os.h"

constexpr uint32_t ENDS_SEEDS = 4096;
constexpr uint32_t ENDS_TURNS = 24;
constexpr uint32_t ENDS_LOOKS = 12;
constexpr uint32_t ENDS_FILES = 5;
constexpr uint32_t ENDS_NAMES = 3;
constexpr uint32_t ENDS_REACH = 16;
constexpr uint32_t ENDS_FOLDERS = 3;
constexpr uint32_t ENDS_IDLE = 1000;
constexpr uint32_t ENDS_SUB = 2;
constexpr uint32_t ENDS_SOLO = 3;
constexpr uint32_t ENDS_NONE = 255;
constexpr size_t ENDS_PATH = 1024;

enum ends_folder : uint32_t {
    FOLDER_MODS,
    FOLDER_SOLO,
    FOLDER_SUB
};

enum ends_shut : uint32_t {
    SHUT_NONE,
    SHUT_SUB,
    SHUT_MODS
};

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
    REACH_STOPPED,
    REACH_BACK,
    REACH_SAME,
    REACH_SWAPPED,
    REACH_PAIR,
    REACH_EXACT,
    REACH_LOCKED,
    REACH_SHUT,
    REACH_AWAY,
    REACH_SUB,
    REACH_GHOST
};

typedef struct {
    char bytes[256];
    size_t len;
    uint32_t id;
    bool hot;
    uint8_t pad[3];
} ends_bytes_t;

typedef struct {
    ends_bytes_t has;
    ends_bytes_t was;
    ends_bytes_t held;
    ends_bytes_t saw;
    uint64_t came;
    uint64_t went;
    uint32_t told;
    bool there;
    bool given;
    bool gave;
    bool undone;
    bool locked;
    bool unseen;
    bool unmet;
    uint8_t pad[5];
} ends_file_t;

typedef struct {
    ends_bytes_t runs;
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
    uint64_t clock;
    uint64_t changed;
    ends_file_t files[ENDS_FILES];
    ends_name_t names[ENDS_NAMES];
    uint32_t seed_count;
    uint32_t reach[ENDS_REACH];
    uint32_t last;
    uint32_t waits;
    uint32_t settle;
    uint32_t gone;
    bool mutant;
    bool stops;
    bool ending;
    bool away[ENDS_FOLDERS];
    bool error;
    bool late;
    bool ghost;
    enum ends_shut shut;
    uint32_t reads;
    const char *cut;
    const char *fault;
    const char *scratch;
    const char *presets;
    char folder[ENDS_PATH];
    char deployment[ENDS_PATH];
} ends_t;

ends_t *ends_get(void);

uint32_t ends_pick(uint32_t below);

uint64_t ends_get_now(void);

void ends_fail(const char *why);

bool ends_refuses(void);

ends_name_t *ends_name_of(const char *identity);

int ends_reload(void *ud, const bridge_artifact_t *a, uint32_t count);

int ends_unload(void *ud, const char *identity);

void ends_forget(void *ud, const char *identity);

uint32_t ends_id_of(const char *identity);

deploy_bridge_t ends_bridge(void);

bool ends_make_place(void);

void ends_remove_place(void);

bool ends_change(void);

bool ends_is_next(uint32_t file);

bool ends_is_held(uint32_t file);

bool ends_is_kept(uint32_t file);

const ends_name_t *ends_get_holder(uint32_t file);

void ends_name_place(uint32_t at);

void ends_path(char *path, uint32_t file);

bool ends_write_solo(void);

void ends_unlock(void);

enum ends_folder ends_folder_of(uint32_t file);

void ends_folder_path(char *path, uint32_t folder);

bool ends_is_shut(uint32_t file);

bool ends_is_blind(void);

int ends_entry(const char *path);

bool ends_make_folders(void);

bool ends_end_ghost(void);

bool ends_remove_folders(void);

void ends_meet(void);

os_folder_t *ends_open(const char *path);

char *ends_read_file(os_folder_t *in, const char *name, size_t *len);

bool ends_is_late(const ends_file_t *f);

void ends_take_away(ends_file_t *f, uint32_t at);

void ends_come_back(const ends_file_t *f, uint32_t at);

uint64_t ends_draw_step(void);

void ends_check_rest(void);

void ends_check_gone(void);

void ends_check_idle(deploy_content_t *c);

void ends_check_run(void);

const char *ends_check(void);

#endif
