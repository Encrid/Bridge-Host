/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

static const fake_entity_t *next_one(const fake_t *f, uint32_t after)
{
    const fake_entity_t *best = nullptr;

    for (uint32_t i = 0; i < f->s.n; i++)
        if ((uint32_t)f->s.e[i].id > after && (!best
            || (uint32_t)f->s.e[i].id < (uint32_t)best->id))
            best = &f->s.e[i];
    return (best);
}

void rig_world(rig_t *r, uint32_t client)
{
    const fake_t *f = &r->worlds[client];
    const fake_entity_t *e = next_one(f, 0);

    if (!e)
        printf("client %u: none\n", client);
    for (; e; e = next_one(f, (uint32_t)e->id)) {
        if (r->wide)
            printf("client %u: %u.%u wide %g\n", client, (uint32_t)e->id,
                (uint32_t)(e->id >> 32),
                rig_read_float(&e->body, sizeof(double)));
        else if (r->rot)
            printf("client %u: %u.%u rot %g x %g\n", client, (uint32_t)e->id,
                (uint32_t)(e->id >> 32),
                rig_read_float(&e->body.hp, sizeof(float)), (double)e->body.x);
        else
            printf("client %u: %u.%u hp %d x %g mark %u table %u\n", client,
                (uint32_t)e->id, (uint32_t)(e->id >> 32), e->body.hp,
                (double)e->body.x, e->mark, e->table);
    }
}

void rig_world_all(rig_t *r, const char *arg)
{
    const uint32_t clients = r->sc.clients < RIG_CLIENTS ? r->sc.clients
        : RIG_CLIENTS;

    for (uint32_t c = 0; c < clients; c++)
        if (!*arg || strtoul(arg, nullptr, 10) == c)
            rig_world(r, c);
}

void rig_counts(const rig_t *r)
{
    net_counts_t n = {};
    char why[NET_WHY_MOST] = "";

    net_server_get_counts(r->server, &n);
    printf("server: sent %llu, received %llu, dropped %llu, bytes %llu\n",
        (unsigned long long)n.sent, (unsigned long long)n.received,
        (unsigned long long)n.dropped, (unsigned long long)n.bytes);
    for (uint32_t c = 0; c < r->sc.clients && c < RIG_CLIENTS; c++) {
        net_client_get_counts(r->clients[c], &n);
        printf("client %u: sent %llu, received %llu, dropped %llu\n", c,
            (unsigned long long)n.sent, (unsigned long long)n.received,
            (unsigned long long)n.dropped);
        if (net_client_get_stalls(r->clients[c], why))
            printf("client %u: stalled: %s\n", c, why);
    }
}

bool rig_show_op(rig_t *r, const char *op, const char *arg)
{
    const uint32_t n = (uint32_t)strtoul(arg, nullptr, 10);

    if (!strcmp(op, "counts"))
        rig_counts(r);
    if (!strcmp(op, "forge") || !strcmp(op, "forgeacks"))
        rig_fuzz(r, op[5] == 'a', arg);
    if (!strcmp(op, "inject"))
        rig_inject(r, arg);
    if (!strcmp(op, "sfault"))
        r->world.fault = n;
    if (!strcmp(op, "flood") || !strcmp(op, "sflood"))
        rig_flood(r, *op == 's' ? PIPE_SERVER : 0, n);
    if (!strcmp(op, "ref") || !strcmp(op, "refs"))
        rig_ref(r, op[3] == 's', arg);
    return (!strcmp(op, "counts") || !strcmp(op, "forge")
        || !strcmp(op, "forgeacks") || !strcmp(op, "inject")
        || !strcmp(op, "sfault") || !strcmp(op, "flood")
        || !strcmp(op, "sflood") || !strcmp(op, "ref") || !strcmp(op, "refs"));
}
