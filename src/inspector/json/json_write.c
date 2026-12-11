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

void json_put_int(json_writer_t *w, int64_t value)
{
    char digits[24] = "";
    int n = snprintf(digits, sizeof(digits), "%lld", (long long)value);

    json_put(w, digits, (size_t)n);
}

void json_put_uint(json_writer_t *w, uint64_t value)
{
    char digits[24] = "";
    int n = snprintf(digits, sizeof(digits), "%llu", (unsigned long long)value);

    json_put(w, digits, (size_t)n);
}

void json_put_float(json_writer_t *w, double value, int digits)
{
    char text[40] = "";
    int n = snprintf(text, sizeof(text), "%.*g", digits, value);

    if (!(value - value == 0.0))
        json_put_text(w, "null");
    else
        json_put(w, text, (size_t)n);
}
