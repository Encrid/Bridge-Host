/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

static bool put(rig_t *r, bool set, const char *form, double value)
{
    char word[48] = "";

    snprintf(word, sizeof(word), form, value);
    return (set ? rig_set(r, word) : rig_op(r, word));
}

static bool same(rig_t *r, uint64_t seed, char *fault)
{
    const fake_entity_t *e = fake_at(&r->worlds[0], 100);
    const fake_entity_t *n = fake_at(&r->world, 100);

    if (!e || !n) {
        snprintf(fault, RIG_FAULT_MOST, "seed %llu: the entity is gone",
            (unsigned long long)seed);
        return (false);
    }
    if (!memcmp(&e->body, &n->body, sizeof(body_t)))
        return (true);
    snprintf(fault, RIG_FAULT_MOST, "seed %llu: client %g %g, newest %g %g",
        (unsigned long long)seed, rig_read_float(&e->body.hp, 4),
        (double)e->body.x, rig_read_float(&n->body.hp, 4), (double)n->body.x);
    return (false);
}

static void move(rig_t *r, uint64_t *s, uint32_t mode)
{
    if (mode & RULE_ANGLE)
        (void)put(r, false, "hp:100:%g", (double)(rig_next(s) % 1440) / 4.0);
    else
        (void)put(r, false, "x:100:%.2f", (double)(rig_next(s) % 800001)
            / 4.0 - 100000.0);
    if (rig_op(r, "step") && rig_op(r, "pump"))
        (void)rig_op(r, "apply");
}

static bool moves(rig_t *r, uint64_t *s, uint32_t mode, char *fault)
{
    const uint64_t seed = *s;
    const uint32_t count = 1 + (uint32_t)(rig_next(s) % 8);

    for (uint32_t m = 0; m < count; m++) {
        move(r, s, mode);
        if (mode & RULE_EACH && !same(r, seed, fault))
            return (false);
        for (uint32_t k = rig_next(s) % 6; k > 0; k--)
            (void)rig_op(r, "apply");
    }
    for (uint32_t k = mode & RULE_SHORT ? 1 : 400; k > 0; k--)
        (void)rig_op(r, "apply");
    return (same(r, seed, fault));
}

bool rig_rule_seed(uint64_t seed, uint32_t mode, char *fault)
{
    rig_t *r = calloc(1, sizeof(*r));
    uint64_t s = seed * 0x9E3779B97F4A7C15ULL + 1;
    bool held = false;

    if (!r)
        return (false);
    rig_defaults(r);
    (void)put(r, true, "blend=%g", (double)(1 + rig_next(&s) % 18) / 20.0);
    (void)(mode & RULE_ANGLE && rig_set(r, "rot=1") && rig_set(r, "marks=6"));
    (void)(mode & RULE_CHAIN && rig_set(r, "keyframe=2")
        && rig_set(r, "links=16"));
    held = rig_open(r) && rig_op(r, "spawn:100:0") && moves(r, &s, mode,
        fault);
    rig_close(r);
    free(r);
    return (held);
}
