/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rig.h"

void rig_hide(rig_t *r, bool on, uint32_t client, uint32_t index)
{
    const uint64_t key = (uint64_t)client << 32 | index;
    uint32_t keep = 0;

    for (uint32_t i = 0; i < r->nhidden; i++)
        if (r->hidden[i] != key)
            r->hidden[keep++] = r->hidden[i];
    r->nhidden = keep;
    if (on && r->nhidden < RIG_HIDDEN)
        r->hidden[r->nhidden++] = key;
}

void rig_step(rig_t *r, bool again)
{
    char why[NET_WHY_MOST] = "";

    r->step += !again;
    if (net_server_step(r->server, r->step, why))
        printf("step %llu: refused: %s\n", (unsigned long long)r->step, why);
}

void rig_replay(const rig_t *r, net_client_t *c)
{
    char why[NET_WHY_MOST] = "";

    for (uint32_t i = 0; i + 1 < r->pipe.logged; i++) {
        (void)net_client_take(c, (net_datagram_t){ r->pipe.log[i].bytes,
            r->pipe.log[i].len }, why);
        (void)net_client_apply(c, nullptr, 0, why);
    }
}

uint8_t rig_forge_value(const uint8_t *values, uint32_t count,
    uint32_t v, uint8_t was)
{
    if (v < count)
        return (values[v]);
    return (was ^ (v == count ? 0x01 : 0x80));
}

double rig_read_float(const void *at, size_t size)
{
    float narrow = 0.0F;
    double wide = 0.0;

    if (size == sizeof(float)) {
        memcpy(&narrow, at, sizeof(narrow));
        return ((double)narrow);
    }
    memcpy(&wide, at, sizeof(wide));
    return (wide);
}
