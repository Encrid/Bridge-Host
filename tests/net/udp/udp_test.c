/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "udp.h"

static enum net_topology get_topology(const char *word)
{
    if (!strcmp(word, "mesh"))
        return (NET_MESH);
    return (strcmp(word, "relay") ? 0 : NET_RELAY);
}

static int run(int count, char **words)
{
    udp_plan_t plan = {};

    if (count == 5 && !strcmp(words[1], "run")) {
        plan.peers = (uint32_t)atoi(words[2]);
        plan.topology = get_topology(words[3]);
        plan.steps = (uint32_t)atoi(words[4]);
        return (udp_run(&plan));
    }
    if (count >= 2 && count <= 3)
        return (udp_alone(count, words));
    return (2);
}

int main(int argc, char **argv)
{
    return (argc > 1 ? run(argc, argv) : rows_run(run));
}
