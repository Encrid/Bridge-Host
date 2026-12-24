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
constexpr uint32_t SAVE_DEPTH_MOST = 8;
constexpr char SAVE_BAD[] =
    "the source refused a description, or gave a bad one";
constexpr uint32_t SAVE_TEXT_WIDTH = sizeof(bridge_text_t);
constexpr uint32_t SAVE_REF_WIDTH = sizeof(uint64_t);
constexpr uint32_t SAVE_HEAD_WORDS = 3;
constexpr uint64_t SAVE_STEPS_MOST = 1U << 26;
constexpr uint32_t SAVE_STEP_NAME = 64;
constexpr uint32_t SAVE_LOST_WHOLE = SAVE_LOST_MOST - 2;

enum save_list : uint8_t {
    SAVE_LISTS,
    SAVE_REFS
};

typedef struct {
    const uint8_t *items;
    uint32_t count;
    uint32_t pad;
} save_items_t;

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
    uint32_t *texts;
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
    save_type_t type;
    const char *name;
    uint32_t name_len;
    enum bridge_storage storage;
    uint32_t size;
    uint32_t text_count;
    uint32_t rows;
    uint32_t off;
    uint32_t world;
    uint32_t world_size;
    enum bridge_storage world_storage;
    uint32_t ref_count;
    uint32_t head_count;
    uint32_t pad;
} save_type_in_t;

typedef struct {
    save_in_t in;
    const save_target_t *t;
    const save_load_config_t *c;
    save_result_t *r;
    save_type_in_t *types;
    bridge_buffer_t *sets;
    uint8_t *arena;
    uint32_t *texts;
    uint32_t *refs;
    uint32_t *heads;
    uint32_t *from;
    save_items_t *found;
    bridge_buffer_t *was;
    uint64_t *map;
    bool *used;
    uint8_t *old;
    uint8_t *value;
    size_t ids_at;
    size_t types_at;
    size_t columns_at;
    size_t arena_size;
    size_t set_count;
    uint64_t steps;
    uint32_t type_count;
    uint32_t entity_count;
    uint32_t text_most;
    uint32_t old_most;
    uint32_t value_most;
    uint32_t ref_most;
    uint32_t head_most;
    uint32_t set_most;
    size_t value_room;
    size_t tail;
    const char *stop;
    bool on;
    uint8_t pad[7];
} save_load_t;

typedef struct {
    const save_type_t *t;
    uint32_t *out;
    uint32_t found;
    uint32_t size;
    uint32_t depth;
    uint32_t pad;
    uint64_t steps;
    bool bad;
    bool deep;
    bool refs;
    uint8_t pad1[5];
} save_texts_t;

typedef struct {
    uint64_t steps;
    bool deep;
    uint8_t pad[7];
} save_seen_t;

struct save_world {
    save_reads_t r;
    char *why;
    bridge_buffer_t *described;
    bridge_buffer_t *sets;
    uint32_t *marks;
    save_type_t *types;
    save_row_t *rows;
    uint32_t *first;
    uint32_t *counts;
    uint32_t *texts;
    bridge_table_row_t *tables;
    save_writes_t wr;
    bridge_edit_t *edits;
    uint8_t *values;
    size_t values_used;
    size_t values_most;
    uint32_t type_count;
    uint32_t set_count;
    uint32_t text_most;
    uint32_t table_count;
    uint32_t edit_count;
    uint32_t size_most;
};

const bridge_description_t *save_view(const bridge_buffer_t *b);

bool save_check_type(const save_type_t *t);

bool save_is_named(const bridge_description_t *d, const char *name,
    uint32_t len);

bool save_add_rows(uint32_t *total, uint32_t rows);

bool save_put_row(save_world_t *w, uint32_t type, save_row_t row);

bool save_count_rows(save_world_t *w, uint32_t type, uint32_t rows);

bool save_add_items(size_t *need, uint32_t count, uint32_t size);

bool save_fits(const save_texts_t *x, const bridge_description_t *d,
    const bridge_field_t *f, uint64_t bytes);

bool save_is_full(const save_texts_t *x);

bool save_goes_on(const save_texts_t *x, uint32_t found);

void save_spend(save_texts_t *x, uint64_t steps);

void save_spend_names(save_texts_t *x, const bridge_field_t *f);

uint32_t save_count_next(const save_type_t *t, uint64_t *steps,
    enum save_list list);

uint32_t save_count_type(const save_type_t *t, uint64_t steps[2]);

bool save_is_deep(const save_type_t *t);

bool save_is_cut(int64_t len);

const char *save_next_loss(const char *text);

void save_walk_texts(save_texts_t *x, const bridge_description_t *d,
    uint64_t base);

uint32_t save_list_fields(const save_type_t *t, uint32_t *out,
    save_seen_t *seen, enum save_list list);

int save_count_refs(save_load_t *l, save_type_in_t *t);

void save_take_refs(save_load_t *l, save_type_in_t *t);

void save_remap(save_load_t *l, const save_type_in_t *t);

void save_name_ref(const save_type_t *t, uint64_t at, char *out);

uint32_t save_given_size(const char *name, uint32_t len);

void save_add_head(save_texts_t *x, uint64_t at, uint32_t size,
    uint32_t item);

void save_add_list(save_texts_t *x, const bridge_description_t *d,
    const bridge_field_t *f, uint64_t base);

int save_count_heads(save_load_t *l, save_type_in_t *t);

bool save_read_lists(save_load_t *l, const save_type_in_t *t, bool write);

void save_take_heads(save_load_t *l, const save_type_in_t *t);

bool save_map_heads(save_load_t *l, const save_type_in_t *t);

bool save_put_lists(save_load_t *l, const save_type_in_t *t);

int save_probe(save_load_t *l, const save_type_in_t *t, bridge_relay_t *r,
    const char *what);

int save_probe_items(save_load_t *l, const save_type_in_t *t);

uint32_t save_take_was(save_load_t *l, const save_type_in_t *t,
    uint32_t item);

uint32_t save_most_size(const save_type_t *t, uint32_t most);

int save_take_memory(save_load_t *l);

void save_free_load(save_load_t *l);

void save_put(save_out_t *out, const void *bytes, size_t len);

void save_put_u32(save_out_t *out, uint32_t value);

uint64_t save_hash(const uint8_t *bytes, size_t len);

bool save_plan_take(save_plan_t *p, const save_source_t *s);

bool save_plan_check(save_plan_t *p);

void save_plan_free(save_plan_t *p);

uint32_t save_get_place(const save_plan_t *p, uint64_t id);

bool save_is_wanted(const save_source_t *s, uint64_t id);

int save_compare_ids(const void *a, const void *b);

size_t save_put_all(const save_plan_t *p, save_out_t *out);

void save_put_column(const save_plan_t *p, uint32_t type, save_out_t *out);

const uint8_t *save_get(save_in_t *in, size_t len);

uint32_t save_get_u32(save_in_t *in);

int save_fail(save_load_t *l, const char *format, ...);

int save_read_head(save_load_t *l);

int save_read_types(save_load_t *l);

int save_find(save_load_t *l);

int save_carry(save_load_t *l);

int save_take_loss(save_load_t *l, const char *name, uint32_t len);

int save_take_losses(save_load_t *l, const save_type_in_t *t,
    const char *text);

int save_walk(save_load_t *l, bool write);

int save_spawn(save_load_t *l);

bool save_world_fail(save_world_t *w, const char *why);

bool save_describe(save_world_t *w, uint32_t index);

bool save_take_types(save_world_t *w);

bool save_take_sets(save_world_t *w);

bool save_walk_world(save_world_t *w);

bool save_take_rows(save_world_t *w);

bool save_check_texts(save_world_t *w);

uint32_t save_world_get_list(void *ud, bridge_list_ref_t ref,
    const void **items);

const save_type_t *save_world_get_type(void *ud, uint32_t type);

bool save_world_flush(void *ud);

bool save_world_queue(save_world_t *w, bridge_edit_t e);

uint32_t save_world_spawn(void *ud, uint64_t *ids, uint32_t count,
    bool keep);

bool save_world_attach(void *ud, uint64_t id, uint32_t type,
    save_bytes_t value);

#endif
