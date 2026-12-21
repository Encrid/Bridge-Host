/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "sim.h"

static bool open_peers(sim_peer_t *peers, const sim_plan_t *plan,
    mailbox_post_t *post)
{
    net_lockstep_config_t c = { plan->peers, 0, SIM_INPUT, plan->delay,
        plan->delay + 8, SIM_CHECK_EVERY, plan->mtu, plan->topology, {}, 0 };
    net_transport_t t;
    char why[NET_WHY_MOST] = "";
    bool opened = true;

    for (uint32_t i = 0; i < plan->peers && opened; i++) {
        c.me = i;
        peers[i].end = (mailbox_end_t){ post, i, 0 };
        t = mailbox_get_transport(&peers[i].end);
        peers[i].l = net_lockstep_open(&c, &t, why);
        opened = peers[i].l != nullptr;
    }
    if (!opened)
        printf("open: %s\n", why);
    return (opened);
}

static void tell_desync(net_lockstep_t *l, uint32_t i)
{
    net_desync_t d;

    if (net_lockstep_get_desync(l, &d))
        printf("peer %u: desync at step %llu with peer %u, mine %llu, "
            "theirs %llu, then %d\n", i, (unsigned long long)d.step, d.peer,
            (unsigned long long)d.mine, (unsigned long long)d.theirs,
            net_lockstep_check(l, 0));
}

static void tell(const sim_peer_t *peers, const sim_plan_t *plan,
    const mailbox_post_t *post)
{
    net_counts_t c;
    bool agree = true;

    for (uint32_t i = 0; i < plan->peers; i++) {
        net_lockstep_get_counts(peers[i].l, &c);
        agree = agree && peers[i].hash == peers[0].hash;
        printf("peer %u: ran %u, dropped %llu\n", i, peers[i].ran,
            (unsigned long long)c.dropped);
        tell_desync(peers[i].l, i);
    }
    printf("agree: %s\n", agree ? "yes" : "no");
    printf("sum: %llu\n", (unsigned long long)peers[0].hash);
    if (peers[0].seen)
        printf("input 0 of peer 1: step %llu\n",
            (unsigned long long)peers[0].seen - 1);
    printf("lost: %u of %u\n", post->lost, post->sends);
}

static bool turn_all(sim_peer_t *peers, const sim_plan_t *plan)
{
    bool going = false;

    for (uint32_t i = 0; i < plan->peers; i++)
        going = sim_turn(&peers[i], plan) || going;
    return (going);
}

int sim_run(const sim_plan_t *plan)
{
    static sim_peer_t peers[NET_PEERS_MOST];
    static mailbox_post_t post;
    uint32_t rounds = 0;
    bool opened;

    post = (mailbox_post_t){ .drop_every = plan->drop };
    for (uint32_t i = 0; i < NET_PEERS_MOST; i++)
        peers[i] = (sim_peer_t){};
    opened = mailbox_open(&post, plan->peers)
        && open_peers(peers, plan, &post);
    while (opened && rounds < SIM_ROUNDS && turn_all(peers, plan))
        rounds++;
    if (opened)
        tell(peers, plan, &post);
    for (uint32_t i = 0; i < plan->peers; i++)
        net_lockstep_close(peers[i].l);
    mailbox_close(&post);
    return (!opened || rounds == SIM_ROUNDS);
}
