/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "nb.h"

static int64_t read_tick(void *ud)
{
    return (bridge_read_tick(((nb_t *)ud)->w));
}

static int64_t take_image(void *ud, void *at, uint64_t len)
{
    return (bridge_take_image(((nb_t *)ud)->w, (bridge_buffer_t){ at, len }));
}

static int64_t take_delta(void *ud, uint32_t since, void *at, uint64_t len)
{
    return (bridge_take_delta(((nb_t *)ud)->w, since,
        (bridge_buffer_t){ at, len }));
}

static int checksum(void *ud, uint64_t *out)
{
    return (bridge_checksum(((nb_t *)ud)->w, out));
}

net_world_t nb_calls(void)
{
    return ((net_world_t){ .read_tick = read_tick, .take_image = take_image,
        .take_delta = take_delta, .checksum = checksum });
}
