/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "world.h"

static int64_t relay(void *ud, const bridge_relay_t *r)
{
    const limit_t *l = ud;
    size_t len = r->len < r->out.len ? r->len : r->out.len;

    if (r->out.len <= LIMIT_SMALL)
        memset(r->out.at, 0, r->out.len);
    memcpy(r->out.at, r->bytes, len < sizeof(l->value) ? len
        : sizeof(l->value));
    if (!r->lost.at || !l->lost)
        return (0);
    memcpy(r->lost.at, l->lost, (size_t)l->lost_len);
    ((char *)r->lost.at)[l->lost_len] = 0;
    return (l->lost_len);
}

static uint32_t spawn(void *, uint64_t *, uint32_t count, bool)
{
    return (count);
}

static bool attach(void *ud, uint64_t, uint32_t, save_bytes_t value)
{
    limit_t *l = ud;
    bridge_items_t h = {};

    if (value.len >= sizeof(h))
        memcpy(&h, value.at, sizeof(h));
    l->attached += h.count;
    return (true);
}

save_target_t limit_get_target(void)
{
    return ((save_target_t){ limit_find_type, limit_get_type, relay, spawn,
        attach, nullptr, world_finish, limit_get() });
}
