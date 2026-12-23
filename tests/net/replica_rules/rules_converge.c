/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules.h"

static void disturb(pipe_t *p, uint64_t *x)
{
    packet_t keep;
    uint32_t i = 0;
    uint32_t j = 0;

    for (uint32_t n = pick(x, 4); n > 0 && p->n > 0; n--) {
        i = pick(x, p->n);
        j = pick(x, p->n);
        if (pick(x, 3) == 0) {
            memmove(&p->q[i], &p->q[i + 1], (p->n - i - 1)
                * sizeof(packet_t));
            p->n--;
        } else if (pick(x, 2) == 0 && p->n < PIPE_MOST) {
            p->q[p->n++] = p->q[i];
        } else {
            keep = p->q[i];
            p->q[i] = p->q[j];
            p->q[j] = keep;
        }
    }
}

static void round_of(rig_t *r, uint64_t *x)
{
    static const char *const OPS[] = { "spawn:%u:%d", "spawn:%u:%d",
        "hp:%u:%d", "x:%u:%d", "kill:%u:%d", "loseacks:%u:%d" };
    uint32_t a = 100 + pick(x, 16);
    const uint32_t op = pick(x, 6);
    int v = 0;

    if (op < 2)
        v = 1 + (int)pick(x, 99);
    else if (op < 4)
        v = (int)pick(x, 2001) - 1000;
    else if (op == 5)
        a = pick(x, 3);
    say(r, OPS[op], a, v);
    if (pick(x, 2) == 0)
        return;
    (void)rig_op(r, "step");
    disturb(&r->pipe, x);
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

bool converge(uint64_t seed, bool late, char *fault, size_t len)
{
    static const char *const CONFIG[] = { "baselines=2", "baselines=4" };
    uint64_t x = seed * 0x9E37'79B9'7F4A'7C15ULL | 1;
    rig_t *r = open_rig(&CONFIG[seed % 2], 1);
    bool ok = false;

    if (!r)
        return (snprintf(fault, len, "the rig does not open"), false);
    for (uint32_t i = 0; i < ROUNDS; i++)
        round_of(r, &x);
    settle(r);
    if (late) {
        (void)rig_op(r, "spawn:115:1");
        say(r, "hp:%u:%d", 115, 5000);
    }
    ok = same(&r->world, &r->worlds[0], fault, len);
    close_rig(r);
    return (ok);
}
