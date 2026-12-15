/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rb.h"

int64_t rb_read_tick(void *ud)
{
    return (bridge_read_tick(ud));
}

int64_t rb_take_image(void *ud, void *at, uint64_t len)
{
    return (bridge_take_image(ud, (bridge_buffer_t){ at, len }));
}

int64_t rb_take_delta(void *ud, uint32_t since, void *at, uint64_t len)
{
    return (bridge_take_delta(ud, since, (bridge_buffer_t){ at, len }));
}

int rb_checksum(void *ud, uint64_t *out)
{
    return (bridge_checksum(ud, out));
}

int rb_apply(void *ud, const void *at, uint64_t len)
{
    return (bridge_apply_image(ud, at, len));
}
