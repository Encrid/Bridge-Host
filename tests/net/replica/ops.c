/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

static void spawn(rig_t *r, uint32_t index, int32_t hp)
{
    fake_t *f = &r->world;

    if (fake_at(f, index) || f->s.n == FAKE_MOST || index >= RIG_INDICES)
        return;
    f->s.e[f->s.n++] = (fake_entity_t){ (uint64_t)++r->gens[index] << 32
        | index, { hp, 0.0F }, 0, 1 };
    fake_touch(f, 1);
}

static void put_value(const rig_t *r, fake_entity_t *e, char op,
    const char *value)
{
    const double wide = strtod(value, nullptr);
    const float narrow = (float)wide;

    if (op == 'x' && r->wide)
        memcpy(&e->body, &wide, sizeof(wide));
    if (op == 'x' && !r->wide)
        e->body.x = narrow;
    if (op == 'h' && r->rot)
        memcpy(&e->body.hp, &narrow, sizeof(narrow));
    if (op == 'h' && !r->rot)
        e->body.hp = (int32_t)strtol(value, nullptr, 10);
}

static void change(rig_t *r, char op, uint32_t index, const char *value)
{
    fake_t *f = &r->world;
    fake_entity_t *e = fake_at(f, index);
    const uint32_t from = e ? e->table : 0;

    if (!e)
        return;
    if (op == 'k') {
        *e = f->s.e[--f->s.n];
        fake_touch(f, from);
        return;
    }
    if (op == 'h' || op == 'x')
        put_value(r, e, op, value);
    if (op == 'm')
        e->mark = (uint32_t)strtoul(value, nullptr, 10);
    e->table = op == 'm' ? 2 : e->table;
    fake_touch(f, from);
    fake_touch(f, e->table);
}

static bool server_op(rig_t *r, const char *op, uint32_t a, const char *b)
{
    if (!strcmp(op, "spawn")) {
        spawn(r, a, (int32_t)strtol(b, nullptr, 10));
        return (true);
    }
    if (!strcmp(op, "spawns"))
        return (rig_spawns(r, a, b));
    if (!strcmp(op, "hp") || !strcmp(op, "x") || !strcmp(op, "mark")
        || !strcmp(op, "kill")) {
        change(r, op[0], a, b);
        return (true);
    }
    if (!strcmp(op, "hide") || !strcmp(op, "show")) {
        rig_hide(r, *op == 'h', a, (uint32_t)strtoul(b, nullptr, 10));
        return (true);
    }
    for (uint32_t i = 0; !strcmp(op, "steps") && i < a; i++)
        rig_step(r, false);
    return (!strcmp(op, "steps"));
}

bool rig_op(rig_t *r, const char *word)
{
    char op[16] = "";
    uint32_t a = 0;
    char b[32] = "0";

    if (!strcmp(word, "step") || !strcmp(word, "again")) {
        rig_step(r, *word == 'a');
        return (true);
    }
    if (sscanf(word, "%15[a-z]:%u:%31s", op, &a, b) >= 2
        && server_op(r, op, a, b))
        return (true);
    return (rig_client_op(r, word));
}
