/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "http.h"

static const char *get_reason(int status)
{
    switch (status) {
        case 200:
            return ("OK");
        case 403:
            return ("Forbidden");
        case 404:
            return ("Not Found");
        case 405:
            return ("Method Not Allowed");
        case 411:
            return ("Length Required");
        case 413:
            return ("Content Too Large");
        case 431:
            return ("Request Header Fields Too Large");
        default:
            return ("Bad Request");
    }
}

size_t inspector_http_write_head(int status, size_t body_len, char *out,
    size_t cap)
{
    int n = snprintf(out, cap, "HTTP/1.1 %d %s\r\nContent-Type: "
        "application/json\r\nContent-Length: %zu\r\nConnection: close"
        "\r\n\r\n", status, get_reason(status), body_len);

    return ((size_t)n < cap ? (size_t)n : 0);
}
