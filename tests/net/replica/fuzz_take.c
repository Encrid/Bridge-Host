/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"
#include "rig.h"

static enum fuzz_verdict judge(int took, const char *why, bool changed)
{
    if (!took)
        return (FUZZ_TAKEN);
    if (!why[0])
        return (FUZZ_MUTE);
    return (changed ? FUZZ_CHANGED : FUZZ_REFUSED);
}

static uint64_t print_counts(const net_counts_t *n, uint64_t h,
    uint64_t more)
{
    const uint64_t dropped = n->dropped + more;

    h = fake_hash(&n->received, sizeof(n->received), h);
    return (fake_hash(&dropped, sizeof(dropped), h));
}

static enum fuzz_verdict try_client(rig_t *r, const fuzz_t *z,
    net_client_t *c, fake_t *w)
{
    const uint32_t queued = r->pipe.n;
    char why[NET_WHY_MOST] = "";
    char applied[NET_WHY_MOST] = "";
    uint64_t before = 0;
    int took = 0;

    rig_replay(r, c);
    before = print_counts(&c->counts, rig_client_print(c, w), 1);
    took = net_client_take(c, (net_datagram_t){ z->bytes, z->len }, why);
    why[0] = r->mute ? '\0' : why[0];
    (void)net_client_apply(c, nullptr, 0, applied);
    w->s.tick += took ? r->spoil : 0;
    r->pipe.n = queued;
    return (judge(took, why, print_counts(&c->counts,
        rig_client_print(c, w), 0) != before));
}

static enum fuzz_verdict try_server(rig_t *r, const fuzz_t *z)
{
    net_server_t *s = r->server;
    uint8_t *kept = fuzz_hold(s);
    const uint64_t before = print_counts(&s->counts, rig_server_print(s), 1);
    char why[NET_WHY_MOST] = "";
    enum fuzz_verdict got = FUZZ_SHUT;
    int took = 0;

    if (!kept)
        return (FUZZ_SHUT);
    took = net_server_take(s, 0, (net_datagram_t){ z->bytes, z->len }, why);
    why[0] = r->mute ? '\0' : why[0];
    s->seats[0].last += took ? r->spoil : 0;
    got = judge(took, why, print_counts(&s->counts, rig_server_print(s), 0)
        != before);
    fuzz_restore(s, kept);
    return (got);
}

enum fuzz_verdict fuzz_try(rig_t *r, const fuzz_t *z, bool acks)
{
    fake_t w = {};
    const net_world_t calls = fake_world(&w);
    const net_transport_t t = pipe_end(&r->ends[0]);
    char why[NET_WHY_MOST] = "";
    net_client_t *c = nullptr;
    enum fuzz_verdict got = FUZZ_SHUT;

    if (acks)
        return (try_server(r, z));
    c = net_client_open(&r->cc, &calls, &t, why);
    if (c)
        got = try_client(r, z, c, &w);
    net_client_close(c);
    return (got);
}
