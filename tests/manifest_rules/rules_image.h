/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef RULES_IMAGE_H
    #define RULES_IMAGE_H
    #include <stddef.h>
    #include <stdint.h>

    #include "bridge_host_manifest.h"

constexpr size_t WORDS_MOST = 65'536;
constexpr size_t IMAGE_MOST = WORDS_MOST + 4'096;
constexpr size_t IMAGE_SPACE = 4'096;
constexpr int SEEDS_MOST = 4096;
constexpr int REFUSALS = 13;
constexpr int REACH_MOST = 16;
constexpr int FORMATS = 4;

typedef struct {
    uint64_t state;
    uint32_t reach[REACH_MOST];
} gen_t;

typedef struct {
    unsigned char bytes[IMAGE_MOST];
    size_t len;
    size_t name_at;
    size_t text_at;
    size_t text_len;
    const char *backend;
    uint64_t kind;
} image_t;

typedef struct {
    char text[WORDS_MOST + 2];
    size_t len;
    char identity[160];
    char config[24];
    char settings[24];
    int64_t abi;
    bool pinned;
    bool reloadable;
    size_t abi_at;
    size_t colon_at;
} said_t;

typedef struct {
    const char *why;
    bool same;
    bool named;
} got_t;

typedef struct {
    uint64_t seeds[SEEDS_MOST];
    int count;
} seeds_t;

typedef bool (*rule_fn_t)(gen_t *g, uint64_t seed, bool mutant);

typedef struct {
    const char *name;
    rule_fn_t check;
    const char *const *items;
    const char *mutant;
    int item_count;
} rule_t;

typedef void (*make_fn_t)(gen_t *g, image_t *im, const said_t *s);

[[nodiscard]] uint64_t gen_next(gen_t *g);
[[nodiscard]] uint64_t gen_below(gen_t *g, uint64_t n);
void gen_put(unsigned char *b, size_t at, uint64_t n, int width);
void gen_letters(gen_t *g, char *out, size_t n);
void gen_fill(gen_t *g, unsigned char *b, size_t n);
void say(gen_t *g, said_t *s, int fault);
void say_long(said_t *s, size_t bytes);
void make_pe(gen_t *g, image_t *im, const said_t *s);
void make_elf(gen_t *g, image_t *im, const said_t *s);
void make_macho(gen_t *g, image_t *im, const said_t *s);
void make(gen_t *g, image_t *im, const said_t *s);
[[nodiscard]] got_t read_copy(const image_t *im, size_t len,
    const said_t *s);
[[nodiscard]] bool rule_read(gen_t *g, uint64_t seed, bool mutant);
[[nodiscard]] bool rule_cut(gen_t *g, uint64_t seed, bool mutant);
[[nodiscard]] bool rule_refuse(gen_t *g, uint64_t seed, bool mutant);
[[nodiscard]] bool rule_edits(gen_t *g, uint64_t seed, bool mutant);
[[nodiscard]] bool rule_own(gen_t *g, uint64_t seed, bool mutant);

#endif
