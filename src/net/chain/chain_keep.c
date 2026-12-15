/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "chain.h"

static bool make_room(chain_slot_t *s, uint64_t bytes)
{
    void *room = nullptr;

    if (bytes <= s->size)
        return (true);
    room = realloc(s->room, bytes);
    if (!room)
        return (false);
    s->room = room;
    s->size = bytes;
    return (true);
}

static int64_t take(const net_chain_t *c, const net_link_t *prev, void *at,
    uint64_t len)
{
    if (!prev)
        return (c->w.take_image(c->w.ud, at, len));
    return (c->w.take_delta(c->w.ud, prev->tick, at, len));
}

static int take_link(net_chain_t *c, chain_slot_t *s, const net_link_t *prev,
    uint64_t step)
{
    const int64_t tick = c->w.read_tick(c->w.ud);
    const bool full = !prev || !(step % c->keyframe)
        || (uint32_t)tick == prev->tick;
    const int64_t bytes = take(c, full ? nullptr : prev, nullptr, 0);
    net_link_t link = { nullptr, 0, step, 0, (uint32_t)tick, full, {} };

    if (tick < 0 || bytes < 0 || !make_room(s, (uint64_t)bytes))
        return (NET_REFUSED);
    if (take(c, full ? nullptr : prev, s->room, (uint64_t)bytes) != bytes
        || c->w.checksum(c->w.ud, &link.sum))
        return (NET_REFUSED);
    link.at = s->room;
    link.bytes = (uint64_t)bytes;
    s->link = link;
    return (0);
}

int net_chain_keep(net_chain_t *c, uint64_t step)
{
    const bool held = c->count > 0;
    net_link_t prev = {};

    if (held && step != c->first + c->count)
        return (NET_REFUSED);
    if (held)
        prev = chain_get_slot(c, step - 1)->link;
    c->first += c->count == c->history;
    c->count -= c->count == c->history;
    if (take_link(c, chain_get_slot(c, step), held ? &prev : nullptr, step))
        return (NET_REFUSED);
    c->first = c->count ? c->first : step;
    c->count++;
    return (0);
}
