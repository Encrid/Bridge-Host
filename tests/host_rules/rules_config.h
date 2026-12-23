/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef RULES_CONFIG_H
    #define RULES_CONFIG_H

    #include <stddef.h>
    #include <stdint.h>

constexpr size_t RULES_HEARD = 65'536;
constexpr int RULES_KEYS = 400;
constexpr size_t RULES_TEXT = 16'384;
constexpr size_t RULES_PATH = 1024;
constexpr size_t RULES_FAULT = 256;
constexpr int RULES_REACH = 5;
constexpr size_t RULES_WHOLE_SAID = 255;

constexpr int TWICE_REFUSED = 0;
constexpr int TWICE_ONE = 1;
constexpr int TWICE_TWENTY = 2;

constexpr int UNKNOWN_REFUSED = 0;
constexpr int UNKNOWN_LONG = 1;
constexpr int UNKNOWN_SHORT = 2;
constexpr int UNKNOWN_FIRST = 3;
constexpr int UNKNOWN_TABLE = 4;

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

typedef bool rules_fn_t(rules_try_t *t);

typedef struct {
    const char *name;
    rules_fn_t *check;
    const char *mutant;
    const char *reach[RULES_REACH];
} rules_rule_t;

[[nodiscard]] rules_heard_t *rules_heard(void);

void rules_hear_clear(void);

[[nodiscard]] const char *rules_seeds(const char *set);

[[nodiscard]] uint64_t rules_next(uint64_t *s);

[[nodiscard]] bool rules_put_file(const char *path, const char *text);

void rules_make_path(char *path, size_t size, const char *name);

void rules_make_key(uint64_t *s, char *key, uint32_t index);

[[nodiscard]] bool rules_twice(rules_try_t *t);

[[nodiscard]] bool rules_unknown(rules_try_t *t);

#endif
