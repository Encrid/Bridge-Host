/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "lockstep.h"

static size_t put_head(const net_lockstep_t *l, uint32_t dest, uint8_t *at)
{
    size_t len = LOCKSTEP_HEAD;
    const lockstep_stream_t *s;

    memcpy(at, LOCKSTEP_MAGIC, sizeof(LOCKSTEP_MAGIC));
    at[2] = LOCKSTEP_VERSION;
    at[3] = LOCKSTEP_KIND;
    wire_put_u16(at + 4, (uint16_t)l->c.me);
    wire_put_u16(at + 6, (uint16_t)l->c.peers);
    for (uint32_t o = 0; o < l->c.peers; o++) {
        if (!lockstep_is_forwarded(&l->c, dest, o, l->c.me))
            continue;
        s = lockstep_get_stream(l, o, LOCKSTEP_INPUTS);
        wire_put_u32(at + len, s->have);
        wire_put_u32(at + len + 4, s[1].have);
        len += LOCKSTEP_ACK;
    }
    return (len);
}

static size_t put_block(const net_lockstep_t *l, uint32_t dest,
    const uint32_t which[2], uint8_t *at)
{
    const lockstep_stream_t *s = lockstep_get_stream(l, which[0], which[1]);
    uint32_t first = *lockstep_get_acked(l, dest, which[0], which[1]);
    size_t room = l->c.mtu - (size_t)(at - l->datagram);
    uint32_t count = s->have - first;

    if (room < LOCKSTEP_BLOCK + s->size || !count)
        return (0);
    if (count > (room - LOCKSTEP_BLOCK) / s->size)
        count = (uint32_t)((room - LOCKSTEP_BLOCK) / s->size);
    wire_put_u16(at, (uint16_t)which[0]);
    at[2] = (uint8_t)which[1];
    at[3] = 0;
    wire_put_u32(at + 4, first);
    wire_put_u16(at + 8, (uint16_t)count);
    for (uint32_t k = first; k < first + count; k++)
        memcpy(at + LOCKSTEP_BLOCK + (size_t)(k - first) * s->size,
            s->records + (size_t)(k % s->slots) * s->size, s->size);
    return (LOCKSTEP_BLOCK + (size_t)count * s->size);
}

static size_t put_blocks(const net_lockstep_t *l, uint32_t dest, size_t len)
{
    uint8_t *count_at = l->datagram + len;
    uint32_t which[2];
    uint16_t blocks = 0;
    size_t put;

    len += LOCKSTEP_BLOCKS;
    for (uint32_t i = 0; i < l->c.peers * LOCKSTEP_STREAMS; i++) {
        which[0] = (i / LOCKSTEP_STREAMS + l->rounds) % l->c.peers;
        which[1] = LOCKSTEP_SUMS - i % LOCKSTEP_STREAMS;
        if (!lockstep_is_forwarded(&l->c, l->c.me, which[0], dest))
            continue;
        put = put_block(l, dest, which, l->datagram + len);
        blocks += put > 0;
        len += put;
    }
    wire_put_u16(count_at, blocks);
    return (len);
}

int lockstep_send(net_lockstep_t *l, uint32_t dest)
{
    size_t len = put_head(l, dest, l->datagram);

    len = put_blocks(l, dest, len);
    if (l->t.send(l->t.ud, dest, l->datagram, len) < 0)
        return (-1);
    l->counts.sent++;
    l->counts.bytes += len;
    return (0);
}
