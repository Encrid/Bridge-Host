/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef MANY_H
    #define MANY_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge_host_manifest.h"

constexpr size_t MANY_WORDS = 65'536;
constexpr size_t MANY_WORD = 64;
constexpr uint32_t MANY_NAMES = 16'384;
constexpr uint32_t MANY_REACH = 7;

enum many_reach : uint32_t {
    REACH_SETTINGS,
    REACH_NAMES,
    REACH_REPEATED,
    REACH_TWICE,
    REACH_SMALL,
    REACH_EQUAL,
    REACH_LOST
};

typedef struct {
    char words[MANY_WORDS];
    char settings[MANY_WORDS];
    uint32_t value[MANY_NAMES];
    uint32_t count;
    uint32_t told;
    bool twice;
    uint8_t pad[3];
    uint32_t reads;
    uint32_t prefix;
    size_t size;
    size_t most;
    size_t settings_len;
    size_t list_len;
    size_t lost;
    uint64_t given;
    uint64_t work;
    uint64_t x;
    const char *seeds;
    bool lists;
    bool mutant;
    bool equal;
    uint8_t gap[5];
    uint32_t reach[MANY_REACH];
} many_t;

many_t *many_get(void);

uint32_t many_pick(uint32_t below);

void many_draw(void);

[[nodiscard]] bool many_parse(void *ud, const char *text,
    manifest_value_t *v);

[[nodiscard]] manifest_host_t many_host(void);

[[nodiscard]] int many_strncmp(const char *a, const char *b, size_t len);

[[nodiscard]] int many_strcmp(const char *a, const char *b);

[[nodiscard]] size_t many_strnlen(const char *text, size_t most);

[[nodiscard]] void *many_malloc(size_t size);

[[nodiscard]] void *many_realloc(void *block, size_t size);

void many_get_name(char *name, uint32_t at);

[[nodiscard]] const char *many_check(void);

[[nodiscard]] const char *many_check_lost(const manifest_module_t *m);

#endif
