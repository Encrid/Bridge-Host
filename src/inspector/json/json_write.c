/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "json.h"

void json_put(json_writer_t *w, const char *bytes, size_t len)
{
    if (w->full || w->cap - w->len < len) {
        w->full = true;
        return;
    }
    memcpy(w->out + w->len, bytes, len);
    w->len += len;
}

void json_put_text(json_writer_t *w, const char *text)
{
    json_put(w, text, strlen(text));
}

static void put_char(json_writer_t *w, unsigned char c)
{
    char escaped[8] = "";

    if (c == '"' || c == '\\')
        snprintf(escaped, sizeof(escaped), "\\%c", c);
    else if (c < 0x20)
        snprintf(escaped, sizeof(escaped), "\\u%04x", c);
    else
        escaped[0] = (char)c;
    json_put_text(w, escaped);
}

void json_put_string(json_writer_t *w, const char *text)
{
    if (!text) {
        json_put_text(w, "null");
        return;
    }
    json_put(w, "\"", 1);
    for (size_t i = 0; text[i]; i++)
        put_char(w, (unsigned char)text[i]);
    json_put(w, "\"", 1);
}

void json_put_int(json_writer_t *w, int64_t value)
{
    char digits[24] = "";
    int n = snprintf(digits, sizeof(digits), "%lld", (long long)value);

    json_put(w, digits, (size_t)n);
}
