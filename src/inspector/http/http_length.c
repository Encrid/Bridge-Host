/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <ctype.h>
#include <string.h>

#include "http.h"

static char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return ((char)(c - 'A' + 'a'));
    return (c);
}

bool http_has_word(const char *bytes, size_t len, const char *word)
{
    size_t n = strlen(word);

    if (len < n)
        return (false);
    for (size_t i = 0; i < n; i++)
        if (to_lower(bytes[i]) != word[i])
            return (false);
    return (true);
}

static int read_digits(const char *at, size_t *length)
{
    size_t i = 0;
    size_t value = 0;

    while (at[i] == ' ')
        i++;
    if (!isdigit((unsigned char)at[i]))
        return (-1);
    for (size_t n = 0; isdigit((unsigned char)at[i]); n++) {
        if (n == HTTP_DIGITS_MOST)
            return (-1);
        value = value * 10 + (size_t)(at[i++] - '0');
    }
    while (at[i] == ' ')
        i++;
    *length = value;
    return (at[i] == '\r' ? 0 : -1);
}

size_t http_find(const char *head, size_t len, size_t from, const char *word)
{
    for (size_t i = from; i + 1 < len; i++)
        if (head[i] == '\n' && http_has_word(head + i + 1, len - i - 1, word))
            return (i + 1 + strlen(word));
    return (0);
}

int http_read_length(const char *head, size_t len, size_t *length)
{
    size_t at = http_find(head, len, 0, "content-length:");

    return (at ? read_digits(head + at, length) : -1);
}
