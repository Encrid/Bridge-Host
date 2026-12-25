/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules.h"

static void make(gram_t *g, uint32_t f, bool valid, uint64_t *x)
{
    *g = (gram_t){};
    fault_of(g, f, x);
    if (!valid)
        return;
    fault_of(g, FAULTS, x);
    g->b[g->len - 1] = 2;
}

static bool take_one(rig_t *r, const gram_t *g, char *fault, size_t len)
{
    char why[NET_WHY_MOST] = "";
    const uint64_t before = rig_client_print(r->clients[0], &r->worlds[0]);

    if (!net_client_take(r->clients[0], (net_datagram_t){ g->b, g->len },
        why))
        return (snprintf(fault, len, "taken"), false);
    if (strcmp(why, g->text))
        return (snprintf(fault, len, "\"%s\", not \"%s\"", why, g->text),
            false);
    if (rig_client_print(r->clients[0], &r->worlds[0]) != before)
        return (snprintf(fault, len, "the state changed"), false);
    return (true);
}

bool refuse(try_t *t)
{
    uint64_t x = t->seed * 0x9E37'79B9'7F4A'7C15ULL | 1;
    rig_t *r = open_rig(nullptr, 0);
    char what[400] = "";
    gram_t g;
    bool ok = true;

    if (!r)
        return (snprintf(t->fault, FAULT_MOST, "the rig does not open"),
            false);
    for (uint32_t i = 0; ok && i < 4 * FAULTS; i++) {
        make(&g, i % FAULTS, t->mutant, &x);
        ok = take_one(r, &g, what, sizeof(what));
        t->reach[i % FAULTS] += ok;
        if (!ok)
            (void)snprintf(t->fault, FAULT_MOST, "fault %u: %s", i % FAULTS,
                what);
    }
    close_rig(r);
    return (ok);
}
