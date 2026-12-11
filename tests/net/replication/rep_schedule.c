/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rep.h"

static void take_candidate(net_candidate_t *c, char *word)
{
    char *end = word;

    c->id = strtoull(end, &end, 10);
    c->importance = (uint32_t)strtoul(end + 1, &end, 10);
    c->last_sent = strtoull(end + 1, &end, 10);
    c->bytes = (uint32_t)strtoul(end + 1, &end, 10);
}

static void print_candidate(const net_candidate_t *c)
{
    printf("id %llu, importance %u, last %llu, bytes %u: priority %llu, ",
        (unsigned long long)c->id, c->importance,
        (unsigned long long)c->last_sent, c->bytes,
        (unsigned long long)c->priority);
    if (c->datagram == NET_HELD)
        printf("held\n");
    else if (c->datagram == NET_TOO_LARGE)
        printf("too large\n");
    else
        printf("datagram %u\n", c->datagram);
}

int rep_schedule(int count, char **words)
{
    net_candidate_t c[REP_WIDE] = {};
    net_budget_t b = {};
    uint32_t n = 0;
    int64_t sent = 0;

    if (count < 6 || strcmp(words[1], "schedule"))
        return (2);
    b.step = strtoull(words[2], nullptr, 10);
    b.budget = (uint32_t)strtoul(words[3], nullptr, 10);
    b.mtu = (uint32_t)strtoul(words[4], nullptr, 10);
    b.header = (uint32_t)strtoul(words[5], nullptr, 10);
    for (int i = 6; i < count; i++)
        take_candidate(&c[n++], words[i]);
    sent = net_schedule(c, n, &b);
    for (uint32_t i = 0; sent >= 0 && i < n; i++)
        print_candidate(&c[i]);
    printf("sent: %lld\n", (long long)sent);
    return (0);
}
