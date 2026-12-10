/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <ctype.h>
#include <string.h>

#include "json.h"

static uint32_t read_escape(const json_reader_t *r, uint32_t at)
{
    if (at >= r->len)
        return (0);
    if (memchr("\"\\/bfnrt", r->text[at], 8))
        return (1);
    if (r->text[at] != 'u' || r->len - at < 5)
        return (0);
    for (uint32_t i = 1; i < 5; i++)
        if (!isxdigit((unsigned char)r->text[at + i]))
            return (0);
    return (5);
}

static uint32_t step_char(const json_reader_t *r, uint32_t at)
{
    unsigned char c = (unsigned char)r->text[at];
    uint32_t escape = 0;

    if (c < 0x20)
        return (0);
    if (c != '\\')
        return (1);
    escape = read_escape(r, at + 1);
    return (escape ? escape + 1 : 0);
}

int json_read_string(json_reader_t *r)
{
    int32_t t = json_take(r, JSON_STRING);
    uint32_t at = r->at + 1;
    uint32_t step = 1;

    while (t >= 0 && step && at < r->len && r->text[at] != '"') {
        step = step_char(r, at);
        at += step;
    }
    if (t < 0 || !step || at >= r->len)
        return (-1);
    r->tokens[t].start = r->at + 1;
    r->tokens[t].len = at - r->at - 1;
    r->tokens[t].next = r->count;
    r->at = at + 1;
    return (0);
}
