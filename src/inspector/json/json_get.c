/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "json.h"

bool json_is(const json_reader_t *r, int32_t token, const char *text)
{
    const json_token_t *t = token >= 0 ? &r->tokens[token] : nullptr;
    size_t n = strlen(text);

    return (t && t->kind == JSON_STRING && t->len == n
        && !memcmp(r->text + t->start, text, n));
}

int32_t json_find(const json_reader_t *r, int32_t object, const char *key)
{
    uint32_t at = (uint32_t)object + 1;

    if (object < 0 || r->tokens[object].kind != JSON_OBJECT)
        return (-1);
    for (uint32_t i = 0; i < r->tokens[object].size; i++) {
        if (json_is(r, (int32_t)at, key))
            return ((int32_t)at + 1);
        at = r->tokens[at + 1].next;
    }
    return (-1);
}

int json_get_u64(const json_reader_t *r, int32_t token, uint64_t *value)
{
    const json_token_t *t = &r->tokens[token];
    uint64_t v = 0;
    uint64_t digit = 0;
    bool over = false;
    char c = '0';

    if (t->kind != JSON_NUMBER)
        return (-1);
    for (uint32_t i = 0; i < t->len && c >= '0' && c <= '9'; i++) {
        c = r->text[t->start + i];
        digit = (uint64_t)(c - '0');
        over |= v > (UINT64_MAX - digit) / 10;
        v = v * 10 + digit;
    }
    if (c < '0' || c > '9' || over)
        return (-1);
    *value = v;
    return (0);
}

int json_get_uint(const json_reader_t *r, int32_t token, uint32_t *value)
{
    uint64_t v = 0;

    if (json_get_u64(r, token, &v) || v > UINT32_MAX)
        return (-1);
    *value = (uint32_t)v;
    return (0);
}
