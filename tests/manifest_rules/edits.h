/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef EDITS_H
    #define EDITS_H

    #include "rules_image.h"

constexpr uint32_t EDITS_FIELDS = 64;
constexpr uint32_t EDITS_TURNS = 24;

typedef struct {
    size_t at;
    int width;
} edits_field_t;

typedef struct {
    edits_field_t all[EDITS_FIELDS];
    uint32_t count;
} edits_fields_t;

typedef struct {
    const unsigned char *bytes;
    size_t len;
} edits_file_t;

typedef struct {
    const char *backend;
    size_t at;
    size_t size;
} edits_place_t;

typedef struct {
    char why[200];
    manifest_t m;
} edits_due_t;

[[nodiscard]] edits_fields_t *edits_fields(void);
void edits_say(gen_t *g, said_t *s);
void edits_change(gen_t *g, image_t *im);
[[nodiscard]] uint64_t edits_number(const edits_file_t *f, size_t at,
    int width);
[[nodiscard]] bool edits_holds(const edits_file_t *f, size_t at,
    const char *text, size_t size);
[[nodiscard]] edits_place_t edits_pe(const edits_file_t *f);
[[nodiscard]] edits_place_t edits_elf(const edits_file_t *f);
[[nodiscard]] edits_place_t edits_macho(const edits_file_t *f);
[[nodiscard]] edits_place_t edits_wasm(const edits_file_t *f);
[[nodiscard]] edits_place_t edits_find(const edits_file_t *f);
void edits_first(edits_due_t *due, const char *word);
void edits_word(edits_due_t *due, const char *word);
void edits_words(const edits_file_t *f, edits_due_t *due);
[[nodiscard]] uint32_t edits_count(const edits_file_t *f, const char *key,
    size_t *at);

#endif
