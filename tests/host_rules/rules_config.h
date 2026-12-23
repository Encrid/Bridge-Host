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

typedef struct {
    char text[RULES_HEARD];
    size_t used;
} rules_heard_t;

typedef bool rules_fn_t(uint64_t seed, bool mutant, char *fault);

[[nodiscard]] rules_heard_t *rules_heard(void);

void rules_hear_clear(void);

[[nodiscard]] const char *rules_seeds(const char *set);

[[nodiscard]] uint64_t rules_next(uint64_t *s);

[[nodiscard]] bool rules_put_file(const char *path, const char *text);

void rules_make_path(char *path, size_t size, const char *name);

void rules_make_key(uint64_t *s, char *key);

[[nodiscard]] bool rules_twice(uint64_t seed, bool mutant, char *fault);

[[nodiscard]] bool rules_unknown(uint64_t seed, bool mutant, char *fault);

#endif
