/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "lockstep.h"

static bool read_head(const net_lockstep_t *l, lockstep_cursor_t *r)
{
    const uint8_t *b = r->bytes;

    if (r->len < LOCKSTEP_HEAD || memcmp(b, LOCKSTEP_MAGIC, 2)
        || b[2] != LOCKSTEP_VERSION || b[3] != LOCKSTEP_KIND)
        return (false);
    if (wire_get(b + 4, 2) != r->from || wire_get(b + 6, 2) != l->c.peers)
        return (false);
    r->at = LOCKSTEP_HEAD;
    return (r->from < l->c.peers && r->from != l->c.me);
}

static void take_ack(net_lockstep_t *l, const lockstep_cursor_t *r,
    uint32_t origin, uint32_t stream)
{
    uint32_t *acked = lockstep_get_acked(l, r->from, origin, stream);
    uint32_t value = wire_get(r->bytes + r->at + stream * 4, 4);
    uint32_t have = lockstep_get_stream(l, origin, stream)->have;

    if (value > *acked && value <= have)
        *acked = value;
}

static bool read_acks(net_lockstep_t *l, lockstep_cursor_t *r)
{
    uint32_t count = lockstep_count_acks(&l->c, l->c.me, r->from);

    if (r->len - r->at < (size_t)count * LOCKSTEP_ACK + LOCKSTEP_BLOCKS)
        return (false);
    for (uint32_t o = 0; o < l->c.peers; o++) {
        if (!lockstep_is_forwarded(&l->c, l->c.me, o, r->from))
            continue;
        for (uint32_t s = 0; r->apply && s < LOCKSTEP_STREAMS; s++)
            take_ack(l, r, o, s);
        r->at += LOCKSTEP_ACK;
    }
    return (true);
}

static bool read_all(net_lockstep_t *l, lockstep_cursor_t *r)
{
    uint32_t blocks = 0;
    bool good = read_head(l, r) && read_acks(l, r);

    if (good)
        blocks = wire_get(r->bytes + r->at, 2);
    r->at += LOCKSTEP_BLOCKS;
    for (uint32_t i = 0; i < blocks && good; i++)
        good = lockstep_read_block(l, r);
    return (good && r->at == r->len);
}

void lockstep_receive(net_lockstep_t *l, uint32_t from, const uint8_t *bytes,
    size_t len)
{
    lockstep_cursor_t r = { bytes, len, 0, from, false };

    if (!read_all(l, &r)) {
        l->counts.dropped++;
        return;
    }
    r = (lockstep_cursor_t){ bytes, len, 0, from, true };
    read_all(l, &r);
    l->counts.received++;
}
