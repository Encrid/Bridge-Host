/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "replica.h"

static int take_acks(net_server_t *s)
{
    char why[NET_WHY_MOST] = "";
    uint32_t from = 0;
    int64_t got = 1;

    for (uint32_t i = 0; i < RECEIVE_MOST && got > 0; i++) {
        got = s->s.t.receive(s->s.t.ud, &from, s->s.datagram, s->s.mtu);
        if (got > 0)
            (void)net_server_take(s, from, (net_datagram_t){ s->s.datagram,
                (size_t)got }, why);
    }
    return (got < 0 ? NET_REFUSED : 0);
}

static int serve(net_server_t *s, uint32_t client, char *why)
{
    const net_budget_t b = { s->step, s->c.budget, s->s.mtu, STATE_HEADER,
        0 };
    const int64_t n = server_pick(s, client, why);

    if (n < 0)
        return (NET_REFUSED);
    (void)net_schedule(s->candidates, (uint32_t)n, &b);
    if (server_send(s, client, (uint32_t)n)) {
        snprintf(why, NET_WHY_MOST, "client %u: the transport failed",
            client);
        return (NET_REFUSED);
    }
    return (0);
}

int net_server_step(net_server_t *s, uint64_t step, char *why)
{
    if (step <= s->step) {
        snprintf(why, NET_WHY_MOST, "step %llu: it must come after step %llu",
            (unsigned long long)step, (unsigned long long)s->step);
        return (NET_REFUSED);
    }
    if (take_acks(s)) {
        snprintf(why, NET_WHY_MOST, "the transport failed");
        return (NET_REFUSED);
    }
    s->step = step;
    if (server_read(s, why))
        return (NET_REFUSED);
    for (uint32_t c = 0; c < s->c.clients; c++)
        if (serve(s, c, why))
            return (NET_REFUSED);
    return (0);
}

void net_server_get_counts(const net_server_t *s, net_counts_t *c)
{
    *c = s->counts;
}
