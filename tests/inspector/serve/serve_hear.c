/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "serve_test.h"

void serve_tell(serve_host_t *h, const char *what, const char *text)
{
    size_t room = sizeof(h->answers) - h->told;
    int n = snprintf(h->answers + h->told, room, "%s%s\n", what, text);

    h->told += (size_t)n < room ? (size_t)n : room - 1;
}

bool serve_drain(serve_host_t *h, bool wait)
{
    const char *bytes = nullptr;
    size_t len = 0;
    size_t room = SERVE_HEARD - 1 - h->used;
    int64_t left = h->end - time(nullptr);
    uint64_t nanos = wait && left > 0 ? (uint64_t)left * SERVE_SECOND : 0;

    if (left <= 0 || os_process_read(h->p, nanos, &bytes, &len) != OS_OUTPUT)
        return (false);
    (void)fwrite(bytes, 1, len, stdout);
    room = len < room ? len : room;
    memcpy(h->heard + h->used, bytes, room);
    h->used += room;
    h->heard[h->used] = 0;
    return (true);
}

void serve_hear(serve_host_t *h)
{
    static const char LISTENS[] = "inspector: listening on 127.0.0.1:";
    const char *at = nullptr;

    while (!at && !strstr(h->heard, "loaded: ") && serve_drain(h, true)) {
        at = strstr(h->heard, LISTENS);
        at = at && strchr(at, '\n') ? at : nullptr;
    }
    h->port = at ? (uint16_t)atoi(at + sizeof(LISTENS) - 1) : 0;
}
