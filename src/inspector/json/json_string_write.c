/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "json.h"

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

void json_put_bytes(json_writer_t *w, const char *bytes, size_t len)
{
    json_put(w, "\"", 1);
    for (size_t i = 0; i < len; i++)
        put_char(w, (unsigned char)bytes[i]);
    json_put(w, "\"", 1);
}

void json_put_string(json_writer_t *w, const char *text)
{
    if (!text) {
        json_put_text(w, "null");
        return;
    }
    json_put_bytes(w, text, strlen(text));
}
