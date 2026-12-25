/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef EDGES_H
    #define EDGES_H

    #include "host.h"

constexpr uint32_t EDGE_SEEDS = 4096;
constexpr uint32_t EDGE_TRIALS = 64;
constexpr uint32_t EDGE_FILES = 6;
constexpr uint32_t EDGE_PATHS = 3;
constexpr uint32_t EDGE_ROUNDS = 12;
constexpr size_t EDGE_TEXT = 256;

typedef struct {
    char name[8];
    char bytes[8];
    uint32_t at;
    uint32_t also;
    uint32_t loads;
    bool dirty[EDGE_PATHS];
    bool loaded;
    bool gone;
    uint8_t pad[3];
} edge_file_t;

struct os_watch {
    uint32_t at;
    bool on;
    uint8_t pad[3];
};

typedef struct {
    bool did[EDGE_ROUNDS];
    bool said[EDGE_ROUNDS];
    uint32_t end;
    uint32_t stop;
    uint32_t ran;
} edge_plan_t;

typedef struct {
    uint64_t seeds[EDGE_SEEDS];
    uint64_t x;
    uint32_t seed_count;
    uint32_t reach[2];
    bool mutant;
    bool refuses;
    bool started;
    bool late;
    bool dropped;
    uint8_t pad[7];
    const char *cut;
    const char *scratch;
    char text[EDGE_TEXT];
    char entered[EDGE_TEXT];
    edge_file_t files[EDGE_FILES];
    os_watch_t watches[EDGE_PATHS];
    uint32_t fails;
    uint32_t calls;
    uint32_t bad_call;
    uint32_t works;
    edge_plan_t plan;
    host_t h;
} edges_t;

typedef struct {
    const char *name;
    const char *(*check)(void);
    const char *mutant;
    const char *reach[2];
} edge_rule_t;

os_folder_t *os_folder_open(const char *path);

void os_folder_close(os_folder_t *f);

int os_folder_set(const char *folder);

uint64_t os_get_now(void);

int os_path_entry(const char *path);

os_watch_t *os_watch_start(const char *folder, uint32_t depth);

int os_watch_take(os_watch_t *w, const char **name);

void os_watch_stop(os_watch_t *w);

char *os_folder_read_file(os_folder_t *f, const char *name, size_t *len);

bool os_signal_is_caught(void);

bridge_world_t *bridge_create(const bridge_config_t *cfg, bridge_sink_fn_t sink,
    void *ud);

int bridge_destroy(bridge_world_t *w);

int edges_seek(FILE *f, long at, int from);

long edges_tell(FILE *f);

edges_t *edges_get(void);

uint32_t edges_pick(uint32_t below);

bool edges_holds(const edge_file_t *e, uint32_t at);

void edges_mark(edge_file_t *e);

void edges_change(edge_file_t *e);

const char *edges_check_file(const edge_file_t *e, bool read);

const char *edges_check_looks(void);

const char *edges_check_rounds(void);

const char *edges_check_beside(void);

const char *edges_check_measure(void);

#endif
