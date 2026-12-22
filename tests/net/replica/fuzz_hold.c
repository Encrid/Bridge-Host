/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "replica.h"
#include "rig.h"

static size_t get_sizes(const net_server_t *s, size_t *sizes)
{
    const size_t seats = (size_t)s->c.clients * s->s.count;

    sizes[0] = seats * sizeof(seat_t);
    sizes[1] = seats * s->s.record;
    sizes[2] = seats * s->s.baselines * (sizeof(uint64_t) + s->s.record);
    sizes[3] = sizeof(net_counts_t);
    return (sizes[0] + sizes[1] + sizes[2] + sizes[3]);
}

static void copy_server(net_server_t *s, uint8_t *kept, bool back)
{
    uint8_t *const parts[4] = { (uint8_t *)s->seats, s->base, s->rings,
        (uint8_t *)&s->counts };
    size_t sizes[4] = {};
    size_t at = 0;

    (void)get_sizes(s, sizes);
    for (uint32_t i = 0; i < 4; i++) {
        if (back)
            memcpy(parts[i], kept + at, sizes[i]);
        else
            memcpy(kept + at, parts[i], sizes[i]);
        at += sizes[i];
    }
}

uint8_t *fuzz_hold(net_server_t *s)
{
    size_t sizes[4] = {};
    uint8_t *kept = malloc(get_sizes(s, sizes));

    if (kept)
        copy_server(s, kept, false);
    return (kept);
}

void fuzz_restore(net_server_t *s, uint8_t *kept)
{
    copy_server(s, kept, true);
    free(kept);
}
