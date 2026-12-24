/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rules.h"

static void round_of(rig_t *r, uint64_t *x, uint32_t *reach)
{
    static const char *const OPS[] = { "spawn:%u:%d", "spawn:%u:%d",
        "hp:%u:%d", "x:%u:%d", "kill:%u:%d", "loseacks:%u:%d" };
    uint32_t a = 100 + pick(x, 16);
    const uint32_t op = pick(x, 6);
    const bool dead = op > 1 && op < 5 && !fake_at(&r->world, a);
    int v = 0;

    if (op < 4)
        v = op < 2 ? 1 + (int)pick(x, 99) : (int)pick(x, 2001) - 1000;
    else if (op == 5)
        a = pick(x, 3);
    say(r, OPS[op], a, v);
    reach[op < 2 ? 0 : op - 1] += !dead && (op != 5 || a > 0);
    if (pick(x, 2) == 0)
        return;
    (void)rig_op(r, "step");
    disturb(&r->pipe, x, reach);
    (void)rig_op(r, "pump");
    (void)rig_op(r, "apply");
}

static bool same(const fake_t *a, fake_t *b, char *fault, size_t len)
{
    const fake_entity_t *e = nullptr;

    if (a->s.n != b->s.n)
        return (snprintf(fault, len, "server holds %u entities, client %u",
            a->s.n, b->s.n), false);
    for (uint32_t i = 0; i < a->s.n; i++) {
        e = fake_find(b, a->s.e[i].id);
        if (!e || e->body.hp != a->s.e[i].body.hp
            || e->body.x != a->s.e[i].body.x)
            return (snprintf(fault, len, "entity %llu differs on the client",
                (unsigned long long)a->s.e[i].id), false);
    }
    return (true);
}

static void settle(rig_t *r)
{
    (void)rig_op(r, "loseacks:0");
    for (uint32_t i = 0; i < QUIET; i++) {
        (void)rig_op(r, "step");
        (void)rig_op(r, "pump");
        (void)rig_op(r, "apply");
    }
}

bool converge(try_t *t)
{
    static const char *const CONFIG[] = { "baselines=2", "baselines=4" };
    uint64_t x = t->seed * 0x9E37'79B9'7F4A'7C15ULL | 1;
    rig_t *r = open_rig(&CONFIG[t->seed % 2], 1);
    bool ok = false;

    if (!r)
        return (snprintf(t->fault, FAULT_MOST, "the rig does not open"),
            false);
    for (uint32_t i = 0; i < ROUNDS; i++)
        round_of(r, &x, t->reach);
    settle(r);
    if (t->mutant) {
        (void)rig_op(r, "spawn:115:1");
        say(r, "hp:%u:%d", 115, 5000);
    }
    ok = same(&r->world, &r->worlds[0], t->fault, FAULT_MOST);
    close_rig(r);
    return (ok);
}
