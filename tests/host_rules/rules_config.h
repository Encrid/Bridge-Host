/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef RULES_CONFIG_H
    #define RULES_CONFIG_H

    #include <stddef.h>
    #include <stdint.h>

    #include "config.h"

constexpr size_t RULES_HEARD = 65'536;
constexpr int RULES_KEYS = 400;
constexpr size_t RULES_TEXT = 16'384;
constexpr size_t RULES_PATH = 1024;
constexpr size_t RULES_FAULT = 256;
constexpr int RULES_REACH = 6;
constexpr size_t RULES_WHOLE_SAID = 255;
constexpr uint64_t RULES_SPREAD = 0x9E37'79B9'7F4A'7C15;
constexpr uint32_t RULES_LEVELS = 32;
constexpr uint32_t RULES_DEEP = 4'000;
constexpr uint32_t RULES_FILES = 256;
constexpr uint32_t RULES_LINKS = 1'024;

constexpr int TWICE_REFUSED = 0;
constexpr int TWICE_ONE = 1;
constexpr int TWICE_TWENTY = 2;

constexpr int UNKNOWN_REFUSED = 0;
constexpr int UNKNOWN_LONG = 1;
constexpr int UNKNOWN_SHORT = 2;
constexpr int UNKNOWN_FIRST = 3;
constexpr int UNKNOWN_TABLE = 4;

constexpr int LEVELS_MOST = 0;
constexpr int LEVELS_OVER = 1;
constexpr int LEVELS_LISTS = 2;
constexpr int LEVELS_TABLES = 3;
constexpr int LEVELS_LINE = 4;

constexpr int TEXTS_READ = 0;
constexpr int TEXTS_END = 1;
constexpr int TEXTS_MANY = 2;

constexpr int DEFAULT_LIST = 0;
constexpr int DEFAULT_TABLE = 1;
constexpr int DEFAULT_LONG = 2;
constexpr int DEFAULT_ONE = 3;
constexpr int DEFAULT_EMPTY = 4;
constexpr int DEFAULT_REFUSED = 5;

constexpr int PRESETS_MOST = 0;
constexpr int PRESETS_OVER = 1;
constexpr int PRESETS_CLASH = 2;
constexpr int PRESETS_LOCAL = 3;
constexpr int PRESETS_SHARED = 4;

typedef struct {
    char text[RULES_HEARD];
    size_t used;
} rules_heard_t;

typedef struct {
    uint64_t seed;
    uint32_t index;
    bool mutant;
    char fault[RULES_FAULT];
    uint32_t *reach;
} rules_try_t;

typedef struct {
    uint32_t files;
    uint32_t links;
    uint32_t from[RULES_LINKS];
    uint32_t into[RULES_LINKS];
    uint32_t value[RULES_FILES + 1];
    uint32_t local;
    bool first[RULES_FILES + 1];
} rules_graph_t;

typedef struct {
    char text[RULES_HEARD];
    uint32_t levels;
    uint32_t tables;
    uint32_t line;
} rules_nest_t;

typedef struct {
    char said[RULES_HEARD];
    char means[RULES_HEARD];
    size_t said_len;
    size_t means_len;
    uint32_t count;
    bool ends;
    uint8_t pad[3];
} rules_texts_t;

typedef struct {
    keyed_t key;
    const config_t *c;
    uint32_t *looks;
} rules_asked_t;

typedef bool rules_fn_t(rules_try_t *t);

typedef struct {
    const char *name;
    rules_fn_t *check;
    const char *mutant;
    const char *reach[RULES_REACH];
} rules_rule_t;

[[nodiscard]] rules_heard_t *rules_heard(void);

[[nodiscard]] bool rules_is_cut(const char *name);

void rules_set_cut(const char *name);

void rules_hear_clear(void);

[[nodiscard]] const char *rules_seeds(const char *set);

[[nodiscard]] uint64_t rules_next(uint64_t *s);

[[nodiscard]] bool rules_put_file(const char *path, const char *text);

void rules_make_path(char *path, size_t size, const char *name);

void rules_make_key(uint64_t *s, char *key, uint32_t index);

void rules_make_nest(uint64_t *s, uint32_t index, rules_nest_t *n);

void rules_draw_graph(uint64_t *s, uint32_t index, rules_graph_t *g);

[[nodiscard]] bool rules_write_graph(const rules_graph_t *g, char *path);

[[nodiscard]] const char *rules_check_find(const rules_graph_t *g,
    const config_t *c);

[[nodiscard]] const char *rules_check_over(const rules_graph_t *g);

void rules_find_graph(rules_graph_t *g, bool flat);

[[nodiscard]] bool rules_levels(rules_try_t *t);

[[nodiscard]] size_t *rules_asked(void);

[[nodiscard]] uint32_t *rules_left(void);

[[nodiscard]] void *rules_malloc(size_t bytes);

[[nodiscard]] bool rules_texts(rules_try_t *t);

void rules_draw_default(uint64_t *s, bool first, rules_texts_t *x);

[[nodiscard]] bool rules_default(rules_try_t *t);

[[nodiscard]] bool rules_presets(rules_try_t *t);

[[nodiscard]] bool rules_twice(rules_try_t *t);

[[nodiscard]] bool rules_unknown(rules_try_t *t);

#endif
