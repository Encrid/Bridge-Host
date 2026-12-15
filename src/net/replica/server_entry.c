/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

seat_t *server_seat(const net_server_t *s, uint32_t client, uint32_t slot)
{
    return (&s->seats[(size_t)client * s->s.count + slot]);
}

uint8_t *server_ring(const net_server_t *s, uint32_t client, uint32_t slot)
{
    return (s->rings + ((size_t)client * s->s.count + slot) * s->s.baselines
        * (sizeof(uint64_t) + s->s.record));
}

static int64_t put_deltas(const net_server_t *s, const uint8_t *from,
    const uint8_t *now, uint8_t *out)
{
    uint64_t mask = 0;
    int64_t used = 0;
    int64_t got = 0;

    for (uint32_t k = 0; k < s->s.types; k++) {
        got = net_delta_encode(&s->s.kinds[k].layout, from + s->s.kinds[k].at,
            now + s->s.kinds[k].at, out + used);
        if (got < 0)
            return (NET_REFUSED);
        mask |= (uint64_t)(got > 0) << k;
        used += got;
    }
    return ((int64_t)mask << 32 | used);
}

static int64_t put_state(const net_server_t *s, uint32_t client,
    uint32_t slot, uint8_t *out)
{
    const seat_t *e = server_seat(s, client, slot);
    const uint64_t base = e->acked && e->newer < s->s.baselines ? e->acked
        : 0;
    const uint8_t *from = base ? s->base + ((size_t)client * s->s.count
        + slot) * s->s.record : s->s.zeros;
    uint8_t *body = out + GONE_ENTRY + 2 * VARINT_MOST;
    const int64_t got = put_deltas(s, from, s->now + (size_t)slot
        * s->s.record, body);
    size_t used = GONE_ENTRY;

    if (got < 0)
        return (NET_REFUSED);
    used += varint_put(out + used, base);
    used += varint_put(out + used, (uint64_t)got >> 32);
    memmove(out + used, body, (size_t)(got & UINT32_MAX));
    return ((int64_t)(used + (size_t)(got & UINT32_MAX)));
}

int64_t server_entry(const net_server_t *s, uint32_t client, uint32_t slot,
    uint8_t *out)
{
    const seat_t *e = server_seat(s, client, slot);

    out[0] = e->left ? ENTRY_GONE : ENTRY_STATE;
    put_u64(out + 1, e->left ? e->held : s->spots[slot].id);
    if (e->left)
        return (GONE_ENTRY);
    return (put_state(s, client, slot, out));
}
