/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "replica.h"

static bool check_window(net_client_t *c, uint64_t step, char *why)
{
    if (step <= c->taken || step - c->taken <= c->window)
        return (true);
    c->stalls++;
    c->late = step;
    return (replica_say(why, "step %llu is past step %llu by more than the "
        "window of %u steps", (unsigned long long)step,
        (unsigned long long)c->taken, c->window));
}

static bool check_header(net_client_t *c, net_datagram_t d, char *why)
{
    const uint8_t *g = d.at;

    if (d.len < STATE_HEADER)
        return (replica_say(why, "the datagram holds %zu bytes: a header needs "
            "%zu", d.len, STATE_HEADER));
    if (g[0] != NET_REPLICA_VERSION)
        return (replica_say(why, "version %u: this part reads version %u",
            g[0], NET_REPLICA_VERSION));
    if (g[1] != KIND_STATES)
        return (replica_say(why, "kind %u: a client takes states, of kind %u",
            g[1], KIND_STATES));
    if (!get_u16(g + 2) || !get_u64(g + 4))
        return (replica_say(why, "the datagram holds %u entries of step %llu: "
            "each from 1", get_u16(g + 2),
            (unsigned long long)get_u64(g + 4)));
    return (check_window(c, get_u64(g + 4), why));
}

static int walk(net_client_t *c, take_t *k, uint16_t count)
{
    k->r.used = STATE_HEADER;
    for (k->entry = 0; k->entry < count; k->entry++)
        if (client_entry(c, k))
            return (NET_REFUSED);
    if (k->r.used == k->r.len)
        return (0);
    snprintf(k->why, NET_WHY_MOST, "the datagram holds %zu bytes past its %u "
        "entries", k->r.len - k->r.used, count);
    return (NET_REFUSED);
}

int net_client_take(net_client_t *c, net_datagram_t d, char *why)
{
    take_t k = { .r = { d.at, d.len, 0 }, .why = why };

    c->checks++;
    if (check_header(c, d, why))
        k.step = get_u64(k.r.at + 4);
    if (!k.step || walk(c, &k, get_u16(k.r.at + 2))) {
        c->counts.dropped++;
        return (NET_REFUSED);
    }
    k.apply = true;
    (void)walk(c, &k, get_u16(k.r.at + 2));
    c->counts.received++;
    c->stalls = 0;
    if (k.kept && k.step > c->top)
        c->top = k.step;
    c->taken = k.step > c->taken ? k.step : c->taken;
    return (0);
}

uint64_t net_client_get_stalls(const net_client_t *c, char *why)
{
    if (c->stalls)
        snprintf(why, NET_WHY_MOST, "%llu datagrams past the window since the "
            "last take: step %llu is past step %llu by more than %u steps",
            (unsigned long long)c->stalls, (unsigned long long)c->late,
            (unsigned long long)c->taken, c->window);
    return (c->stalls);
}
