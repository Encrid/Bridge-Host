/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

size_t rig_hex(const char *hex, uint8_t *out, size_t most)
{
    size_t n = 0;
    unsigned int byte = 0;

    while (n < most && hex[0] && hex[1] && sscanf(hex, "%2x", &byte) == 1) {
        out[n++] = (uint8_t)byte;
        hex += 2;
    }
    return (n);
}

void rig_take(rig_t *r, const char *arg, bool acks)
{
    uint8_t bytes[PIPE_BYTES];
    uint32_t client = 0;
    const char *hex = strchr(arg, '/');
    size_t len = 0;
    char why[NET_WHY_MOST] = "";
    int got = 0;

    if (hex)
        client = (uint32_t)strtoul(arg, nullptr, 10);
    len = rig_hex(hex ? hex + 1 : arg, bytes, sizeof(bytes));
    if (acks)
        got = net_server_take(r->server, client, (net_datagram_t){ bytes,
            len }, why);
    else
        got = net_client_take(r->clients[0], (net_datagram_t){ bytes, len },
            why);
    if (got)
        printf("take: refused: %s\n", why);
    else
        printf("take: 0\n");
}

void rig_inject(rig_t *r, const char *arg)
{
    const char *hex = strchr(arg, '/');
    packet_t *p = &r->pipe.q[r->pipe.n];

    if (!hex || r->pipe.n == PIPE_MOST)
        return;
    p->len = rig_hex(hex + 1, p->bytes, PIPE_BYTES);
    p->from = (uint32_t)strtoul(arg, nullptr, 10);
    p->to = 0;
    r->pipe.n++;
}

void rig_flood(rig_t *r, uint32_t to, uint32_t n)
{
    packet_t *p = nullptr;

    for (uint32_t i = 0; i < n && r->pipe.n < PIPE_MOST; i++) {
        p = &r->pipe.q[r->pipe.n++];
        *p = (packet_t){ .len = 1, .from = 0, .to = to };
    }
}

uint8_t rig_forge_value(const uint8_t *values, uint32_t count,
    uint32_t v, uint8_t was)
{
    if (v < count)
        return (values[v]);
    return (was ^ (v == count ? 0x01 : 0x80));
}
