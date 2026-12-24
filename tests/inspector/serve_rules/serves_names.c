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
    const uint32_t most = serves_pick(4) ? 256 : 300;
    bool good = true;
    uint32_t byte = 0;

    for (uint32_t i = 0; i < 4; i++) {
        byte = serves_pick(most);
        good = good && byte < 256;
        serves_say(c, "%s%u", i ? "." : "", byte);
    }
    return (good);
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
