/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

static void pump_one(rig_t *r, uint32_t c, bool apply)
{
    char why[NET_WHY_MOST] = "";

    if (!apply && net_client_pump(r->clients[c]))
        printf("pump %u: refused\n", c);
    if (apply && net_client_apply(r->clients[c], r->chains[c], r->now, why))
        printf("apply %u: refused: %s\n", c, why);
}

static void run_one(rig_t *r, uint32_t c, int8_t add)
{
    if (net_client_input(r->clients[c], r->now, &add) && r->cc.input_bytes)
        printf("input %u: refused\n", c);
    if (fake_run(&r->worlds[c], r->now, &add))
        printf("run %u: refused\n", c);
    if (r->chains[c] && net_chain_keep(r->chains[c], r->now))
        printf("keep %u: refused\n", c);
}

static void each(rig_t *r, const char *op, const char *arg)
{
    const uint32_t clients = r->sc.clients < RIG_CLIENTS ? r->sc.clients
        : RIG_CLIENTS;
    const uint32_t only = *arg ? (uint32_t)strtoul(arg, nullptr, 10)
        : UINT32_MAX;

    r->now += !strcmp(op, "run");
    for (uint32_t c = 0; c < clients; c++) {
        if (!strcmp(op, "run"))
            run_one(r, c, (int8_t)strtol(arg, nullptr, 10));
        else if (only == UINT32_MAX || only == c)
            pump_one(r, c, !strcmp(op, "apply"));
    }
}

static bool set_flag(rig_t *r, const char *op, const char *arg)
{
    const uint32_t n = (uint32_t)strtoul(arg, nullptr, 10);

    if (!strcmp(op, "lose"))
        r->pipe.lose = n;
    if (!strcmp(op, "loseacks"))
        r->pipe.lose_acks = n;
    if (!strcmp(op, "fail"))
        r->pipe.fail = n;
    if (!strcmp(op, "break"))
        r->worlds[0].fault = n;
    return (!strcmp(op, "lose") || !strcmp(op, "loseacks")
        || !strcmp(op, "fail") || !strcmp(op, "break"));
}

bool rig_client_op(rig_t *r, const char *word)
{
    char arg[RIG_ARG] = "";
    char op[16] = "";

    if (sscanf(word, "%15[a-z]:%8191s", op, arg) < 1)
        return (false);
    if (!strcmp(op, "pump") || !strcmp(op, "apply") || !strcmp(op, "run")) {
        each(r, op, arg);
        return (true);
    }
    if (!strcmp(op, "world"))
        rig_world_all(r, arg);
    else if (!strcmp(op, "take") || !strcmp(op, "acks"))
        rig_take(r, arg, *op == 'a');
    else
        return (set_flag(r, op, arg) || rig_show_op(r, op, arg));
    return (true);
}
