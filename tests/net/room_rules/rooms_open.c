/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rooms.h"

bool rooms_open(drawn_t *d, uint64_t memory, char *why)
{
    const net_world_t w = rooms_world();
    const net_transport_t t = rooms_transport();
    net_server_t *s = nullptr;
    net_client_t *c = nullptr;

    d->server.memory = memory;
    d->client.memory = memory;
    rooms_get()->asked = 0;
    if (d->serves)
        s = net_server_open(&d->server, &w, &t, why);
    else
        c = net_client_open(&d->client, &w, &t, why);
    net_server_close(s);
    net_client_close(c);
    return (s || c);
}

bool rooms_fits(const net_replica_config_t *c)
{
    return ((uint64_t)c->count * c->type_count <= UINT32_MAX);
}

const char *rooms_edits(uint64_t x, bool mutant)
{
    static drawn_t d;
    char why[NET_WHY_MOST] = "";
    bool fits = false;

    for (uint32_t i = 0; i < ROOMS_TRIALS; i++) {
        rooms_draw_replicas(&x, &d);
        d.serves = false;
        fits = rooms_fits(&d.client.replica);
        rooms_get()->reach[!fits]++;
        why[0] = 0;
        if (rooms_open(&d, UINT64_MAX, why) != (fits != mutant))
            return (fits ? "a client whose edits fit is refused"
                : "a client of more than 4294967295 edits opens");
        if (!fits && !strstr(why, " are more than 4294967295 edits"))
            return ("a client of too many edits gives another reason");
    }
    return (nullptr);
}
