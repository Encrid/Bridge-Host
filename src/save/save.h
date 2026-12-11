/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef SAVE_H
    #define SAVE_H

    #include "bridge_host_save.h"

static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);

constexpr uint8_t SAVE_MAGIC[8] = { 'B', 'H', 'S', 'A', 'V', 'E', 0, 0 };
constexpr uint32_t SAVE_HEAD = 32;
constexpr uint32_t SAVE_HASH = 8;
constexpr uint32_t SAVE_SINGLETON = UINT32_MAX;
constexpr uint32_t SAVE_KINDS = 17;
constexpr uint32_t SAVE_DEPTH_MOST = 8;
constexpr char SAVE_BAD[] =
    "the source refused a description, or gave a bad one";
constexpr uint32_t SAVE_TEXT_WIDTH = sizeof(bridge_text_t);

typedef struct {
    uint8_t *bytes;
    size_t at;
} save_out_t;

typedef struct {
    uint64_t id;
    uint32_t row;
    uint32_t pad;
} save_pair_t;

typedef struct {
    const save_source_t *s;
    uint32_t *order;
    uint64_t *ids;
    save_pair_t *pairs;
    uint32_t types;
    uint32_t id_count;
} save_plan_t;

typedef struct {
    const uint8_t *bytes;
    size_t len;
    size_t at;
    bool bad;
} save_in_t;

typedef struct {
    const char *path;
    const char *type;
    uint32_t path_len;
    uint32_t type_len;
    uint32_t offset;
    uint32_t count;
    enum bridge_field_kind kind;
    uint32_t world;
    uint32_t width;
    uint32_t pad;
} save_field_in_t;

typedef struct {
    const char *name;
    uint32_t name_len;
    enum bridge_kind kind;
    enum bridge_storage storage;
    uint32_t size;
    uint32_t field_count;
    uint32_t first;
    uint32_t world;
    uint32_t pad;
} save_type_in_t;

typedef struct {
    save_in_t in;
    const save_target_t *t;
    const save_load_config_t *c;
    save_result_t *r;
    save_type_in_t *types;
    save_field_in_t *fields;
    uint64_t *map;
    bool *used;
    uint8_t *value;
    size_t ids_at;
    size_t columns_at;
    uint32_t type_count;
    uint32_t entity_count;
    uint32_t value_most;
    bool on;
    uint8_t pad[3];
} save_load_t;

struct save_world {
    save_reads_t r;
    char *why;
    save_type_t *types;
    save_field_t *fields;
    char *names;
    save_row_t *rows;
    uint32_t *first;
    uint32_t *counts;
    bridge_table_row_t *tables;
    save_writes_t wr;
    bridge_edit_t *edits;
    uint8_t *values;
    size_t name_used;
    size_t name_most;
    uint32_t type_count;
    uint32_t field_count;
    uint32_t field_most;
    uint32_t table_count;
    uint32_t edit_count;
    uint32_t size_most;
    bool over;
    uint8_t pad[7];
};

typedef struct {
    save_world_t *w;
    uint64_t base;
    uint64_t size;
    uint32_t depth;
    uint32_t len;
    char path[SAVE_NAME_MOST + 1];
    char type[SAVE_NAME_MOST + 1];
} save_flat_t;

uint32_t save_get_width(const save_field_t *f);

bool save_is_width(enum bridge_field_kind kind, uint32_t width);

void save_put(save_out_t *out, const void *bytes, size_t len);

void save_put_u32(save_out_t *out, uint32_t value);

void save_put_name(save_out_t *out, const char *name);

uint64_t save_hash(const uint8_t *bytes, size_t len);

bool save_plan_take(save_plan_t *p, const save_source_t *s);

void save_plan_free(save_plan_t *p);

uint32_t save_get_place(const save_plan_t *p, uint64_t id);

bool save_is_wanted(const save_source_t *s, uint64_t id);

int save_compare_ids(const void *a, const void *b);

size_t save_put_all(const save_plan_t *p, save_out_t *out);

void save_put_column(const save_plan_t *p, uint32_t type, save_out_t *out);

const uint8_t *save_get(save_in_t *in, size_t len);

uint32_t save_get_u32(save_in_t *in);

const char *save_get_name(save_in_t *in, uint32_t *len);

int save_fail(save_load_t *l, const char *format, ...);

int save_read_head(save_load_t *l);

int save_read_types(save_load_t *l);

int save_match(save_load_t *l);

int save_check_width(save_load_t *l, const save_type_in_t *t,
    const save_field_t *wf, const save_field_in_t *f);

int save_walk(save_load_t *l, bool write);

int save_spawn(save_load_t *l);

bool save_world_fail(save_world_t *w, const char *why);

const bridge_description_t *save_describe(save_world_t *w, const char *name,
    uint32_t index);

bool save_copy_text(const bridge_description_t *d, uint32_t at, uint32_t len,
    char *out);

const char *save_keep(save_world_t *w, const char *text);

void save_put_field(save_world_t *w, const save_field_t *f, const char *path,
    const char *type);

bool save_flatten(save_flat_t *fl, const bridge_description_t *d);

bool save_put_items(save_flat_t *fl, const bridge_description_t *d,
    const bridge_field_t *f);

bool save_take_types(save_world_t *w);

bool save_walk_world(save_world_t *w);

bool save_take_rows(save_world_t *w);

bool save_check_texts(save_world_t *w);

uint32_t save_world_get_text(void *ud, const void *cell, const char **text);

const save_type_t *save_world_get_type(void *ud, uint32_t type);

bool save_world_flush(void *ud);

uint64_t save_world_spawn(void *ud, uint64_t id);

bool save_world_attach(void *ud, uint64_t id, uint32_t type,
    const void *value);

bool save_world_put_text(void *ud, void *cell, const char *text,
    uint32_t len);

#endif
