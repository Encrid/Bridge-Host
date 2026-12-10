/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "lockstep.h"

static bool read_records(net_lockstep_t *l, lockstep_cursor_t *r,
    const uint32_t which[2], uint32_t count)
{
    lockstep_stream_t *s = lockstep_get_stream(l, which[0], which[1]);
    uint32_t first = wire_get(r->bytes + r->at + 4, 4);
    const uint8_t *records = r->bytes + r->at + LOCKSTEP_BLOCK;
    bool taken = r->apply;

    if (r->len - r->at - LOCKSTEP_BLOCK < (size_t)count * s->size)
        return (false);
    for (uint32_t k = 0; k < count && taken; k++)
        if (first + k == s->have)
            taken = lockstep_put_record(l, which[0], which[1],
                records + (size_t)k * s->size);
    r->at += LOCKSTEP_BLOCK + (size_t)count * s->size;
    return (true);
}

bool lockstep_read_block(net_lockstep_t *l, lockstep_cursor_t *r)
{
    uint32_t which[2];

    if (r->len - r->at < LOCKSTEP_BLOCK)
        return (false);
    which[0] = wire_get(r->bytes + r->at, 2);
    which[1] = r->bytes[r->at + 2];
    if (which[0] >= l->c.peers || which[1] >= LOCKSTEP_STREAMS
        || !lockstep_is_forwarded(&l->c, r->from, which[0], l->c.me))
        return (false);
    return (read_records(l, r, which, wire_get(r->bytes + r->at + 8, 2)));
}
