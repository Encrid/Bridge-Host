/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "lockstep.h"
#include "room.h"

static uint32_t get_kept(const net_lockstep_t *l, uint32_t origin,
    uint32_t stream)
{
    uint32_t low = UINT32_MAX;
    const lockstep_stream_t *s;

    if (stream == LOCKSTEP_INPUTS)
        return (l->ran);
    if (origin != l->c.me)
        return (lockstep_get_stream(l, l->c.me, stream)->have);
    for (uint32_t o = 0; o < l->c.peers; o++) {
        s = lockstep_get_stream(l, o, stream);
        if (o != l->c.me && s->have < low)
            low = s->have;
    }
    return (low);
}

uint32_t lockstep_get_low(const net_lockstep_t *l, uint32_t origin,
    uint32_t stream)
{
    uint32_t low = get_kept(l, origin, stream);
    const uint32_t *acked;

    for (uint32_t d = 0; d < l->c.peers; d++) {
        acked = lockstep_get_acked(l, d, origin, stream);
        if (lockstep_is_forwarded(&l->c, l->c.me, origin, d) && *acked < low)
            low = *acked;
    }
    return (low);
}

bool lockstep_put_record(net_lockstep_t *l, uint32_t origin, uint32_t stream,
    const uint8_t *record)
{
    lockstep_stream_t *s = lockstep_get_stream(l, origin, stream);

    if (s->have >= net_plus(lockstep_get_low(l, origin, stream), s->slots))
        return (false);
    memcpy(s->records + (size_t)(s->have % s->slots) * s->size, record,
        s->size);
    s->have++;
    if (stream == LOCKSTEP_SUMS)
        lockstep_compare(l, origin, s->have - 1);
    return (true);
}

static void stop_desync(net_lockstep_t *l, uint32_t peer, uint32_t k,
    const uint8_t *sums[2])
{
    l->desynced = true;
    l->desync = (net_desync_t){ (uint64_t)k * l->c.check_every,
        wire_get_u64(sums[0]), wire_get_u64(sums[1]), peer, 0 };
}

void lockstep_compare(net_lockstep_t *l, uint32_t origin, uint32_t k)
{
    const lockstep_stream_t *mine = lockstep_get_stream(l, l->c.me,
        LOCKSTEP_SUMS);
    const lockstep_stream_t *other;
    const uint8_t *sums[2];

    for (uint32_t o = 0; o < l->c.peers && !l->desynced; o++) {
        other = lockstep_get_stream(l, o, LOCKSTEP_SUMS);
        if (o == l->c.me || (origin != l->c.me && o != origin)
            || k >= other->have || k >= mine->have)
            continue;
        sums[0] = mine->records + (size_t)(k % mine->slots) * LOCKSTEP_SUM;
        sums[1] = other->records + (size_t)(k % other->slots) * LOCKSTEP_SUM;
        if (memcmp(sums[0], sums[1], LOCKSTEP_SUM))
            stop_desync(l, o, k, sums);
    }
}
