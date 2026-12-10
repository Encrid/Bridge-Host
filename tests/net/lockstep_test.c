/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "sim.h"

static enum net_topology get_topology(const char *word)
{
    if (!strcmp(word, "mesh"))
        return (NET_MESH);
    return (strcmp(word, "relay") ? 0 : NET_RELAY);
}

static int open_one(char **words)
{
    net_lockstep_config_t c = {};
    uint32_t *fields[] = { &c.peers, &c.me, &c.input_bytes, &c.input_delay,
        &c.window, &c.check_every, &c.mtu, &c.relay };
    char why[NET_WHY_MOST] = "";
    net_transport_t t = {};
    net_lockstep_t *l;

    for (uint32_t i = 0; i < 8; i++)
        *fields[i] = (uint32_t)strtoul(words[i + 2], nullptr, 10);
    c.topology = get_topology(words[10]);
    l = net_lockstep_open(&c, &t, why);
    printf("open: %s\n", l ? "taken" : why);
    net_lockstep_close(l);
    return (l == nullptr);
}

static int run_plan(int count, char **words)
{
    sim_plan_t plan = { 0, 0, 0, 0, UINT32_MAX, 0, 0, 0, {} };

    plan.peers = (uint32_t)atoi(words[2]);
    plan.topology = get_topology(words[3]);
    plan.delay = (uint32_t)atoi(words[4]);
    plan.steps = (uint32_t)atoi(words[5]);
    plan.drop = (uint32_t)atoi(words[6]);
    plan.mtu = (uint32_t)atoi(words[7]);
    if (count > 9) {
        plan.bad_peer = (uint32_t)atoi(words[8]);
        plan.bad_step = (uint32_t)atoi(words[9]);
    }
    return (sim_run(&plan));
}

static int run(int count, char **words)
{
    if (count == 11 && !strcmp(words[1], "open"))
        return (open_one(words));
    if (count >= 8 && !strcmp(words[1], "run"))
        return (run_plan(count, words));
    if (count == 3 && !strcmp(words[1], "datagram"))
        return (datagram_run(words[2]));
    return (2);
}

int main(int argc, char **argv)
{
    return (argc > 1 ? run(argc, argv) : rows_run(run));
}
