/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "json.h"

static uint32_t count_digits(const json_reader_t *r, uint32_t at)
{
    uint32_t n = 0;

    while (at + n < r->len && r->text[at + n] >= '0'
        && r->text[at + n] <= '9')
        n++;
    return (n);
}

static bool read_fraction(const json_reader_t *r, uint32_t *at)
{
    uint32_t n = 0;

    if (*at >= r->len || r->text[*at] != '.')
        return (true);
    n = count_digits(r, *at + 1);
    *at += n + 1;
    return (n > 0);
}

static bool read_exponent(const json_reader_t *r, uint32_t *at)
{
    uint32_t n = 0;

    if (*at >= r->len || (r->text[*at] != 'e' && r->text[*at] != 'E'))
        return (true);
    (*at)++;
    if (*at < r->len && (r->text[*at] == '+' || r->text[*at] == '-'))
        (*at)++;
    n = count_digits(r, *at);
    *at += n;
    return (n > 0);
}

int json_read_number(json_reader_t *r)
{
    int32_t t = json_take(r, JSON_NUMBER);
    uint32_t at = r->at + (r->text[r->at] == '-');
    uint32_t n = count_digits(r, at);

    if (t < 0 || !n || (n > 1 && r->text[at] == '0'))
        return (-1);
    at += n;
    if (!read_fraction(r, &at) || !read_exponent(r, &at))
        return (-1);
    r->tokens[t].len = at - r->at;
    r->tokens[t].next = r->count;
    r->at = at;
    return (0);
}
