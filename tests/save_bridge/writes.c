/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge.h"

static int spawn(void *ud, const char *identity, uint64_t *ids,
    uint32_t count)
{
    return (bridge_spawn(ud, identity, ids, count));
}

static int64_t alloc(void *ud, const char *identity, const void *bytes,
    uint32_t len)
{
    return (bridge_alloc(ud, identity, bytes, len));
}

static int write(void *ud, const char *identity, const bridge_edit_t *edits,
    uint32_t count)
{
    return (bridge_write(ud, identity, edits, count));
}

static int64_t relay(void *ud, const bridge_relay_t *r)
{
    return (bridge_relay(ud, r));
}

save_writes_t bridge_save_writes(bridge_world_t *w, const char *identity)
{
    return ((save_writes_t){ spawn, bridge_save_spawn_at, alloc, write,
        relay, w, identity, 64, 0 });
}
