/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef JSON_H
    #define JSON_H

    #include <stddef.h>
    #include <stdint.h>

constexpr uint32_t JSON_DEPTH_MOST = 32;

enum json_kind : uint8_t {
    JSON_OBJECT = 1,
    JSON_ARRAY = 2,
    JSON_STRING = 3,
    JSON_NUMBER = 4,
    JSON_TRUE = 5,
    JSON_FALSE = 6,
    JSON_NULL = 7
};

typedef struct {
    uint32_t start;
    uint32_t len;
    uint32_t size;
    uint32_t next;
    enum json_kind kind;
    uint8_t pad[3];
} json_token_t;

typedef struct {
    const char *text;
    json_token_t *tokens;
    uint32_t len;
    uint32_t at;
    uint32_t count;
    uint32_t most;
    uint32_t depth;
    bool full;
    uint8_t pad[3];
} json_reader_t;

typedef struct {
    char *out;
    size_t cap;
    size_t len;
    bool full;
    uint8_t pad[7];
} json_writer_t;

int json_read(json_reader_t *r);

int json_read_value(json_reader_t *r);

int32_t json_take(json_reader_t *r, enum json_kind kind);

void json_skip_space(json_reader_t *r);

int json_read_number(json_reader_t *r);

int json_read_string(json_reader_t *r);

int json_read_object(json_reader_t *r);

int json_read_array(json_reader_t *r);

int32_t json_find(const json_reader_t *r, int32_t object, const char *key);

bool json_is(const json_reader_t *r, int32_t token, const char *text);

int json_get_u64(const json_reader_t *r, int32_t token, uint64_t *value);

int json_get_uint(const json_reader_t *r, int32_t token, uint32_t *value);

void json_put(json_writer_t *w, const char *bytes, size_t len);

void json_put_text(json_writer_t *w, const char *text);

void json_put_string(json_writer_t *w, const char *text);

void json_put_bytes(json_writer_t *w, const char *bytes, size_t len);

void json_put_int(json_writer_t *w, int64_t value);

void json_put_uint(json_writer_t *w, uint64_t value);

void json_put_float(json_writer_t *w, double value, int digits);

#endif
