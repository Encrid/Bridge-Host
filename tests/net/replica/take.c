/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "replica.h"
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

static uint64_t print_of(const rig_t *r, bool acks)
{
    if (acks)
        return (rig_server_print(r->server));
    return (rig_client_print(r->clients[0], &r->worlds[0]));
}

void rig_take(rig_t *r, const char *arg, bool acks)
{
    uint8_t bytes[PIPE_BYTES];
    const char *hex = strchr(arg, '/');
    const uint32_t client = hex ? (uint32_t)strtoul(arg, nullptr, 10) : 0;
    const size_t len = rig_hex(hex ? hex + 1 : arg, bytes, sizeof(bytes));
    const uint64_t before = print_of(r, acks);
    char why[NET_WHY_MOST] = "";
    int got = 0;

    if (acks)
        got = net_server_take(r->server, client, (net_datagram_t){ bytes,
            len }, why);
    else
        got = net_client_take(r->clients[0], (net_datagram_t){ bytes, len },
            why);
    r->worlds[0].s.tick += got ? r->spoil : 0;
    if (!got)
        printf("take: 0\n");
    else
        printf("take: refused: %s\ntake: %s\n", why, print_of(r, acks)
            != before ? "changed" : "unchanged");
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
