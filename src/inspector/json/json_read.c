/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "json.h"

void json_skip_space(json_reader_t *r)
{
    while (r->at < r->len && (r->text[r->at] == ' ' || r->text[r->at] == '\t'
        || r->text[r->at] == '\n' || r->text[r->at] == '\r'))
        r->at++;
}

int32_t json_take(json_reader_t *r, enum json_kind kind)
{
    r->full = r->count >= r->most;
    if (r->full)
        return (-1);
    r->tokens[r->count] = (json_token_t){ r->at, 0, 0, 0, kind, {} };
    return ((int32_t)r->count++);
}

static int read_word(json_reader_t *r, const char *word, enum json_kind kind)
{
    uint32_t n = (uint32_t)strlen(word);
    int32_t t = json_take(r, kind);

    if (t < 0 || r->len - r->at < n || memcmp(r->text + r->at, word, n))
        return (-1);
    r->at += n;
    r->tokens[t].len = n;
    r->tokens[t].next = r->count;
    return (0);
}

int json_read_value(json_reader_t *r)
{
    json_skip_space(r);
    if (r->at >= r->len)
        return (-1);
    switch (r->text[r->at]) {
        case '{':
            return (json_read_object(r));
        case '[':
            return (json_read_array(r));
        case '"':
            return (json_read_string(r));
        case 't':
            return (read_word(r, "true", JSON_TRUE));
        case 'f':
            return (read_word(r, "false", JSON_FALSE));
        case 'n':
            return (read_word(r, "null", JSON_NULL));
        default:
            return (json_read_number(r));
    }
}

int json_read(json_reader_t *r)
{
    r->at = 0;
    r->count = 0;
    r->depth = 0;
    r->full = false;
    if (json_read_value(r))
        return (-1);
    json_skip_space(r);
    return (r->at == r->len ? 0 : -1);
}
