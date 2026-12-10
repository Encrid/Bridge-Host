/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "lockstep.h"

int net_lockstep_input(net_lockstep_t *l, const void *bytes)
{
    if (l->desynced)
        return (NET_DESYNC);
    return (!lockstep_put_record(l, l->c.me, LOCKSTEP_INPUTS, bytes));
}

static bool is_check_missing(const net_lockstep_t *l)
{
    const lockstep_stream_t *s = lockstep_get_stream(l, l->c.me,
        LOCKSTEP_SUMS);

    if (!l->ran || (l->ran - 1) % l->c.check_every)
        return (false);
    return (s->have != (l->ran - 1) / l->c.check_every + 1);
}

int net_lockstep_step(net_lockstep_t *l, uint64_t *step, void *inputs)
{
    const lockstep_stream_t *s;
    uint8_t *into = inputs;

    if (l->desynced)
        return (NET_DESYNC);
    if (is_check_missing(l))
        return (NET_WAIT);
    for (uint32_t o = 0; o < l->c.peers; o++)
        if (lockstep_get_stream(l, o, LOCKSTEP_INPUTS)->have <= l->ran)
            return (NET_WAIT);
    for (uint32_t o = 0; o < l->c.peers; o++) {
        s = lockstep_get_stream(l, o, LOCKSTEP_INPUTS);
        memcpy(into + (size_t)o * s->size,
            s->records + (size_t)(l->ran % s->slots) * s->size, s->size);
    }
    *step = l->ran;
    l->ran++;
    return (0);
}

int net_lockstep_check(net_lockstep_t *l, uint64_t sum)
{
    uint8_t record[LOCKSTEP_SUM];

    if (l->desynced)
        return (NET_DESYNC);
    if (!is_check_missing(l))
        return (NET_REFUSED);
    wire_put_u64(record, sum);
    return (!lockstep_put_record(l, l->c.me, LOCKSTEP_SUMS, record));
}
