/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "http.h"

static size_t read_byte(const char *text, size_t len, uint32_t *byte)
{
    size_t used = 0;

    *byte = 0;
    while (used < len && used < 3 && text[used] >= '0' && text[used] <= '9')
        *byte = *byte * 10 + (uint32_t)(text[used++] - '0');
    return (*byte <= UINT8_MAX ? used : 0);
}

static bool is_address(const char *text, size_t len, const uint8_t *address)
{
    bool any = !(address[0] | address[1] | address[2] | address[3]);
    bool same = true;
    uint32_t bytes[4] = {};
    size_t used = 0;

    for (int i = 0; i < 4; i++) {
        if (i && (!len || *text != '.'))
            return (false);
        text += i > 0;
        len -= i > 0;
        used = read_byte(text, len, &bytes[i]);
        if (!used)
            return (false);
        text += used;
        len -= used;
        same = same && bytes[i] == address[i];
    }
    return (!len && (any || same || bytes[0] == 127));
}

static bool is_host(const char *text, const uint8_t *address)
{
    size_t len = strcspn(text, "\r\n");
    size_t port = 0;

    while (len && *text == ' ') {
        text++;
        len--;
    }
    while (len && text[len - 1] == ' ')
        len--;
    while (port < len && text[len - 1 - port] >= '0'
        && text[len - 1 - port] <= '9')
        port++;
    if (port < len && text[len - 1 - port] == ':')
        len -= port + 1;
    return ((len == 9 && http_has_word(text, len, "localhost"))
        || is_address(text, len, address));
}

bool inspector_http_is_host(const char *head, size_t len,
    const uint8_t *address)
{
    size_t at = http_find(head, len, 0, "host:");

    while (at && is_host(head + at, address))
        at = http_find(head, len, at, "host:");
    return (!at);
}

bool http_is_foreign(const char *head, size_t len)
{
    return (http_find(head, len, 0, "origin:") > 0);
}
