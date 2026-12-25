/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "http.h"

static size_t find_head(const char *bytes, size_t len)
{
    size_t most = len < INSPECTOR_HEAD_MOST ? len : INSPECTOR_HEAD_MOST;

    for (size_t i = 0; i + 3 < most; i++)
        if (!memcmp(bytes + i, "\r\n\r\n", 4))
            return (i + 4);
    return (0);
}

static int refuse(inspector_http_t *h, int status)
{
    h->status = status;
    return (-1);
}

static bool has_text(const char *bytes, size_t len, const char *text)
{
    size_t n = strlen(text);

    return (len >= n && !memcmp(bytes, text, n));
}

static int check_line(const char *bytes, size_t head, inspector_http_t *h)
{
    if (!has_text(bytes, head, "POST "))
        return (refuse(h, 405));
    if (!has_text(bytes + 5, head - 5, "/ "))
        return (refuse(h, 404));
    if (!has_text(bytes + 7, head - 7, "HTTP/1."))
        return (refuse(h, 400));
    return (0);
}

int inspector_http_read(const char *bytes, size_t len, size_t body_most,
    inspector_http_t *h)
{
    size_t head = find_head(bytes, len);
    size_t length = 0;

    *h = (inspector_http_t){};
    if (!head && len >= INSPECTOR_HEAD_MOST)
        return (refuse(h, 431));
    if (!head)
        return (INSPECTOR_HTTP_MORE);
    if (check_line(bytes, head, h))
        return (-1);
    if (http_is_foreign(bytes, head))
        return (refuse(h, 403));
    if (http_read_length(bytes, head, &length))
        return (refuse(h, 411));
    if (length > body_most)
        return (refuse(h, 413));
    if (len - head < length)
        return (INSPECTOR_HTTP_MORE);
    *h = (inspector_http_t){ head, length, 200, 0 };
    return (0);
}
