/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef FAKE_H
    #define FAKE_H

    #include "bridge_host_save.h"

constexpr uint32_t SHOW_PATH = 256;

typedef struct {
    const char *name;
    enum bridge_field_kind kind;
    uint32_t offset;
    uint32_t count;
    const char *type;
} fake_field_t;

typedef struct {
    const char *name;
    enum bridge_kind kind;
    uint32_t size;
    enum bridge_storage storage;
    const fake_field_t *fields;
    uint32_t field_count;
    uint32_t pad;
} fake_type_t;

typedef uint32_t (*show_list_fn_t)(void *ud, const uint8_t *value,
    uint32_t at, const void **items);

typedef struct {
    const save_type_t *t;
    show_list_fn_t get_list;
    void *ud;
    const uint8_t *value;
    uint32_t len;
    uint32_t pad;
    char path[SHOW_PATH];
} show_t;

uint32_t fake_describe(const fake_type_t *t, uint8_t *out);

void show_value(const save_type_t *t, const void *value,
    show_list_fn_t get_list, void *ud);

void show_list(show_t *s, const bridge_description_t *d,
    const bridge_field_t *f, const uint8_t *at);

void show_item(const show_t *s, enum bridge_field_kind kind, uint32_t width,
    const uint8_t *at);

void show_fields(show_t *s, const bridge_description_t *d,
    const uint8_t *at);

const char *show_name(const save_type_t *t);

const bridge_description_t *show_find(const save_type_t *t,
    const bridge_description_t *d, const bridge_field_t *f);

#endif
