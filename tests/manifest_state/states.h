/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef STATES_H
    #define STATES_H

    #include <stdint.h>
    #include <stdio.h>

    #include "bridge_host_manifest.h"

constexpr uint32_t STATES_SEEDS = 4'096;
constexpr uint32_t STATES_KEYS = 25;
constexpr uint32_t STATES_NUMBERS = 17;
constexpr uint32_t STATES_LISTS = 20;
constexpr uint32_t STATES_SETTINGS = 4;
constexpr uint32_t STATES_PHASES = 3;
constexpr uint32_t STATES_ENTRIES = STATES_LISTS + STATES_SETTINGS
    + STATES_PHASES;
constexpr uint32_t STATES_WORDS = 100;
constexpr uint32_t STATES_WORD = 64;
constexpr size_t STATES_FILE = 8'192;
constexpr size_t STATES_LOG = 1 << 16;
constexpr uint32_t STATES_TRIES = 16'384;

enum states_reach : uint8_t {
    REACH_TAKEN,
    REACH_REFUSED,
    REACH_SPLIT,
    REACH_TWICE,
    REACH_LIST,
    REACH_PATH,
    REACH_PHASE,
    REACH_COUNT
};

typedef struct {
    const char *name;
    enum manifest_check check;
    int64_t none;
} states_key_t;

typedef struct {
    char text[STATES_LOG];
    size_t len;
} states_log_t;

typedef struct {
    char name[STATES_WORD];
    char path[STATES_WORD];
    manifest_value_t stated;
    manifest_value_t own;
    enum manifest_check check;
    int host;
    uint32_t own_count;
} states_entry_t;

typedef struct {
    uint64_t seeds[STATES_SEEDS];
    uint32_t seed_count;
    uint32_t reach[REACH_COUNT];
    uint64_t x;
    bool mutant;
    bool spoilt;
    bool failed;
    states_entry_t entries[STATES_ENTRIES];
    uint32_t setting_count;
    uint32_t phase_count;
    uint32_t undeclared;
    char words[STATES_WORDS][STATES_FILE / 16];
    uint32_t word_count;
    unsigned char file[STATES_FILE];
    size_t file_len;
    manifest_t who;
    states_log_t got;
    states_log_t due;
    states_log_t config;
} states_t;

typedef struct {
    const states_entry_t *entry;
    const manifest_value_t *value;
    const char *text;
} states_found_t;

[[nodiscard]] states_t *states_get(void);
[[nodiscard]] uint32_t states_pick(uint32_t below);
[[nodiscard]] int64_t states_whole(void);
[[nodiscard]] const char *states_text(void);
void states_fail(const char *why);

void states_draw_value(manifest_value_t *v, uint32_t depth);
void states_draw_fit(manifest_value_t *v, enum manifest_check check);
void states_copy(const manifest_value_t *from, manifest_value_t *to);

[[gnu::format(printf, 2, 3)]] void states_put(states_log_t *log,
    const char *form, ...);
void states_put_value(states_log_t *log, const manifest_value_t *v);
void states_put_told(states_log_t *log, const manifest_told_t *told);
void states_put_numbers(states_log_t *log, const int64_t *n);
void states_put_names(states_log_t *log, const char *const *names,
    int64_t count);
void states_put_config(states_log_t *log, const bridge_module_config_t *cfg);

[[nodiscard]] const manifest_rule_t *states_rule(enum manifest_check check);
[[nodiscard]] bool states_allows(const manifest_value_t *v,
    const manifest_rule_t *rule);
[[nodiscard]] const states_key_t *states_key(uint32_t at);
[[nodiscard]] const states_key_t *states_find_key(const char *name);

[[nodiscard]] states_entry_t *states_find_entry(const char *name);
void states_draw_module(void);
void states_free_module(void);
void states_draw_words(void);
void states_add_word(const char *key, const char *value);
void states_make_file(void);
[[nodiscard]] uint32_t states_count_words(const char *key,
    const char **value);

[[nodiscard]] bool states_parse(void *ud, const char *text,
    manifest_value_t *v);
[[nodiscard]] int states_find(void *ud, const char *const *names,
    uint32_t depth, manifest_found_t *found);
[[nodiscard]] manifest_host_t states_host(void);

void states_due_told(enum manifest_told_kind kind, const char *name,
    const manifest_value_t *v, const char *why);
[[nodiscard]] states_found_t states_due_find(const char *name,
    enum manifest_check check);
[[nodiscard]] bool states_due_words(void);
[[nodiscard]] bool states_due_names(uint32_t at);
[[nodiscard]] bool states_due_phases(void);
[[nodiscard]] bool states_due_settings(void);
[[nodiscard]] bool states_due(void);

void states_check_setting(const manifest_value_t *v);
void states_check_values(void);
void states_check_state(void);
void states_check_keys(void);
void states_check_seed(uint64_t seed, bool values);

#endif
