/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "sim.h"

static const uint8_t VALID[] = {
    'B', 'H', 1, 1, 1, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    1, 0, 0, 0, 2, 0, 0, 0, 1, 0, 9, 9, 9, 9
};
static const datagram_change_t CHANGES[] = {
    { "ok", 16, 0, 1, 1, -14, 0 }, { "block", 0, 'B', 1, 1, 0, 0 },
    { "short", 0, 'B', 1, 1, -25, 0 }, { "magic", 1, 'X', 1, 1, 0, 0 },
    { "version", 2, 2, 1, 1, 0, 0 }, { "kind", 3, 0, 1, 1, 0, 0 },
    { "sender", 4, 0, 1, 1, 0, 0 }, { "self", 4, 0, 0, 1, 0, 0 },
    { "stranger", 4, 5, 5, 1, 0, 0 }, { "peers", 6, 3, 1, 1, 0, 0 },
    { "acks", 0, 'B', 1, 1, -20, 0 }, { "ack", 8, 9, 1, 1, 0, 0 },
    { "origin", 18, 0, 1, 1, 0, 0 }, { "far", 18, 5, 1, 1, 0, 0 },
    { "stream", 20, 2, 1, 1, 0, 0 }, { "count", 26, 5, 1, 1, 0, 0 },
    { "tail", 0, 'B', 1, 1, 1, 0 }, { "gap", 22, 3, 1, 1, 0, 0 },
    { "blocks", 16, 3, 1, 1, 0, 0 }, { "flood", 16, 0, 1, 300, -14, 0 },
    { "deaf", 0, 'B', 1, 1, 0, 1 }, { "mute", 0, 'B', 1, 1, 0, 2 }
};
constexpr uint32_t CHANGE_COUNT = sizeof(CHANGES) / sizeof(CHANGES[0]);

static void post_letter(mailbox_post_t *post, const datagram_change_t *c)
{
    mailbox_letter_t *letter;

    for (uint32_t i = 0; i < c->copies; i++) {
        letter = &post->boxes[0].letters[i];
        memcpy(letter->bytes, VALID, sizeof(VALID));
        letter->bytes[c->at] = c->value;
        letter->from = c->from;
        letter->len = (uint32_t)((int32_t)sizeof(VALID) + c->len);
    }
    post->boxes[0].count = c->copies;
    post->broken = c->broken;
}

static uint32_t run_steps(net_lockstep_t *l)
{
    uint8_t input[NET_PEERS_MOST * SIM_INPUT] = {};
    uint64_t step = 0;
    uint32_t ran = 0;
    int result = net_lockstep_input(l, input);

    for (uint32_t i = 0; i < 8 && !result; i++) {
        result = net_lockstep_step(l, &step, input);
        ran += !result;
        if (result == 1)
            result = net_lockstep_check(l, 0);
    }
    return (ran);
}

static void tell_letter(net_lockstep_t *l, mailbox_post_t *post,
    const datagram_change_t *change)
{
    net_counts_t counts;

    post_letter(post, change);
    printf("pump: %d\n", net_lockstep_pump(l));
    net_lockstep_get_counts(l, &counts);
    printf("received: %llu, dropped: %llu\n",
        (unsigned long long)counts.received,
        (unsigned long long)counts.dropped);
    printf("steps: %u\n", run_steps(l));
}

static int take_letter(const datagram_change_t *change)
{
    static mailbox_post_t post;
    mailbox_end_t end = { &post, 0, 0 };
    net_lockstep_config_t c = { 2, 0, SIM_INPUT, 2, 8, 100, 1200, NET_MESH,
        {}, 0 };
    net_transport_t t = mailbox_get_transport(&end);
    char why[NET_WHY_MOST] = "";
    net_lockstep_t *l = nullptr;

    post = (mailbox_post_t){};
    if (mailbox_open(&post, 2))
        l = net_lockstep_open(&c, &t, why);
    if (l)
        tell_letter(l, &post, change);
    net_lockstep_close(l);
    mailbox_close(&post);
    return (l == nullptr);
}

int datagram_run(const char *kind)
{
    for (uint32_t i = 0; i < CHANGE_COUNT; i++)
        if (!strcmp(CHANGES[i].kind, kind))
            return (take_letter(&CHANGES[i]));
    return (2);
}
