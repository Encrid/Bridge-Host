/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "serves.h"

static bool draw_name(os_socket_t *c)
{
    static const char *const NAMES[] = { "localhost", "LocalHost",
        "a.example", "localhost.a.example", "127.0.0.1.a.example", "",
        "127.0.0", "127.0.0.1.2", "127.0.0.256", "127..0.1", "xlocalhost",
        "1270.0.0.1", "127.0.0.x" };
    const uint32_t i = serves_pick(sizeof(NAMES) / sizeof(*NAMES));

    serves_say(c, "%s", NAMES[i]);
    return (i < 2);
}

static bool draw_address(os_socket_t *c)
{
    const uint8_t *a = serves_get()->config.address;
    uint8_t b[4] = { a[0], a[1], a[2], a[3] };
    bool any = !(a[0] | a[1] | a[2] | a[3]);
    bool same = serves_pick(3);

    if (any || !same)
        b[serves_pick(4)] = (uint8_t)serves_pick(256);
    serves_say(c, "%u.%u.%u.%u", b[0], b[1], b[2], b[3]);
    return (any || !memcmp(a, b, 4) || b[0] == 127);
}

bool serves_draw_host(os_socket_t *c)
{
    static const char *const HEADERS[] = { "Host:", "host: ", "HOST:  " };
    bool good = false;

    serves_say(c, "%s", HEADERS[serves_pick(3)]);
    good = serves_pick(2) ? draw_name(c) : draw_address(c);
    if (serves_pick(2))
        serves_say(c, ":%u", serves_pick(65'536));
    serves_say(c, "%s\r\n", serves_pick(4) ? "" : " ");
    return (good);
}
