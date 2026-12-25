/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef BRIDGE_HOST_CONFIG_H
    #define BRIDGE_HOST_CONFIG_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge.h"
    #include "host_alloc.h"
    #include "toml.h"

constexpr uint32_t CONFIG_FILES = 256;

typedef struct {
    char *path;
    char *folder;
    char *whole;
    toml_t toml;
    uint32_t *named;
    uint32_t named_count;
    int32_t by;
    uint32_t by_line;
    bool reading;
} cfile_t;

typedef struct {
    cfile_t *files;
    uint32_t count;
    int32_t local;
    uint32_t refused;
} config_t;

typedef struct {
    const value_t *value;
    uint32_t file;
    uint32_t line;
} said_t;

typedef struct {
    said_t at;
    said_t other;
} found_t;

typedef struct {
    const char *const *names;
    uint32_t depth;
} keyed_t;

typedef struct {
    const char *tables[3];
    keyed_t key;
} module_key_t;

typedef bool states_fn(const cfile_t *f, const void *asked, said_t *said);

typedef struct {
    const config_t *c;
    states_fn *states;
    const void *asked;
    said_t first[CONFIG_FILES + 1];
    bool seen[CONFIG_FILES + 1];
    uint32_t count;
} finding_t;

typedef struct {
    const char *prefix;
    states_fn *states;
    const void *asked;
} shown_t;

enum check : uint8_t {
    CHECK_FLAG = MANIFEST_CHECK_FLAG,
    CHECK_COUNT = MANIFEST_CHECK_COUNT,
    CHECK_LIMIT = MANIFEST_CHECK_LIMIT,
    CHECK_LEVEL = MANIFEST_CHECK_LEVEL,
    CHECK_NAMES = MANIFEST_CHECK_NAMES,
    CHECK_NAMES_NONE = MANIFEST_CHECK_NAMES_NONE,
    CHECK_ERROR = MANIFEST_CHECK_ERROR,
    CHECK_TEXT = MANIFEST_CHECK_TEXT,
    CHECK_SETTING = MANIFEST_CHECK_SETTING,
    CHECK_AUTHOR = MANIFEST_CHECK_AUTHOR,
    CHECK_SPLIT = MANIFEST_CHECK_SPLIT,
    CHECK_ARRIVE = MANIFEST_CHECK_SPLIT + 1,
    CHECK_ROUNDS,
    CHECK_PAIRS,
    CHECK_SIZE,
    CHECK_VALUE,
    CHECK_RECORD,
    CHECK_MODULE_PAIRS,
    CHECK_PORT,
    CHECK_ADDRESS,
    CHECK_IDENTITY,
    CHECK_GAP
};

typedef struct {
    const char *name;
    enum check check;
    uint8_t width;
    size_t at;
    int64_t none;
    const char *table;
    bool fixed;
} key_rule_t;

typedef struct {
    uint8_t address[4];
    uint32_t port;
    uint32_t connections;
    uint32_t requests;
    uint32_t write;
    uint32_t tokens;
    uint32_t rows;
    uint32_t page;
    uint32_t bytes;
    uint32_t room;
    uint32_t describe;
    enum bridge_flag socket;
    enum bridge_flag remote;
    uint8_t pad[2];
} inspect_t;

typedef struct {
    bridge_config_t world;
    inspect_t inspector;
    uint32_t rounds;
    enum bridge_flag live;
    enum bridge_flag usage;
    uint8_t written;
    uint8_t failing;
    uint32_t files;
    uint32_t depth;
    uint32_t settle;
    uint32_t gone;
} deployment_t;

extern const key_rule_t WORLD_KEYS[];
extern const uint32_t WORLD_KEY_COUNT;
extern const key_rule_t BUDGET_KEYS[];
extern const uint32_t BUDGET_KEY_COUNT;

[[nodiscard]] const key_rule_t *config_get_rule(const key_rule_t *rules,
    uint32_t count, const char *table, const char *name);

uint32_t config_get_names(const key_rule_t *rule, const char **names);

void config_put(void *into, const key_rule_t *rule, const value_t *v);

[[nodiscard]] size_t config_folder_size(const char *path);

[[nodiscard]] const char *config_go_beside(char *name);

[[nodiscard]] char *config_path(const config_t *c, uint32_t file,
    const char *path);

[[nodiscard]] char *config_get_folder(const char *path);

[[nodiscard]] int32_t config_add_file(config_t *c, char *path, int32_t by,
    uint32_t line);

[[nodiscard]] int32_t config_add_named(config_t *c, char *path, int32_t by,
    uint32_t line);

[[nodiscard]] int32_t config_find_whole(const config_t *c, const char *whole);

void config_say_chain(const config_t *c, int32_t from, int32_t to);

[[nodiscard]] int32_t config_take_file(config_t *c, char *path, int32_t by,
    uint32_t line);

[[nodiscard]] bool config_read(config_t *c, const char *name);

void config_free(config_t *c);

void config_free_file(cfile_t *f);

[[nodiscard]] uint32_t config_check(config_t *c);

[[nodiscard]] const char *config_check_world(const entry_t *e, bool local);

[[nodiscard]] const char *config_check_backend(const entry_t *e, bool local);

[[nodiscard]] const char *config_check_ranges(const entry_t *e, bool local);

[[nodiscard]] const char *config_check_content(const entry_t *e);

[[nodiscard]] const char *config_check_module(const config_t *c,
    const entry_t *e);

[[nodiscard]] const char *config_check_value(const value_t *v,
    enum check check);

[[nodiscard]] int64_t config_read_address(const char *text);

[[nodiscard]] const char *config_check_unloads(const value_t *v);

void config_find_first(finding_t *f);

[[nodiscard]] found_t config_find(const config_t *c, states_fn *states,
    const void *asked);

[[nodiscard]] said_t config_find_key(const config_t *c,
    const char *const *names, uint32_t depth);

[[nodiscard]] bool config_states_key(const cfile_t *f, const void *asked,
    said_t *said);

[[nodiscard]] bool config_states_module(const cfile_t *f, const void *asked,
    said_t *said);


[[nodiscard]] manifest_names_t config_names(const config_t *c,
    const keyed_t *under);

void config_say_key(const char *const *names, uint32_t depth);

[[nodiscard]] bool config_say_found(const config_t *c, const keyed_t *key,
    const found_t *f, const char *prefix);

void config_say_where(const config_t *c, const said_t *said);

void config_say_over(const config_t *c, states_fn *states,
    const void *asked, const said_t *at);

void config_say_value(const config_t *c, const keyed_t *key,
    const found_t *f, const shown_t *how);

#endif
