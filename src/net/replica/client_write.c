/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"

static uint32_t put_ends(net_client_t *c)
{
    uint32_t n = 0;
    place_t *p = nullptr;

    for (uint32_t i = 0; i < c->s.count; i++) {
        p = &c->places[i];
        if (!p->dirty || !p->world || (p->alive && p->world == p->id))
            continue;
        c->edits[n++] = (net_edit_t){ NET_EDIT_DESTROY, 0, p->world,
            nullptr };
        p->world = 0;
    }
    return (n);
}

static uint32_t put_spawns(net_client_t *c)
{
    uint32_t n = 0;

    for (uint32_t i = 0; i < c->s.count; i++)
        if (c->places[i].dirty && c->places[i].alive
            && c->places[i].world != c->places[i].id)
            c->ids[n++] = c->places[i].id;
    return (n);
}

static uint32_t put_one(net_client_t *c, uint32_t i, uint32_t n)
{
    const place_t *p = &c->places[i];
    const uint8_t *state = shape_kept(&c->s, client_ring(c, i), (p->next
        + c->s.baselines - 1) % c->s.baselines) + sizeof(uint64_t);

    for (uint32_t t = 0; t < c->s.types; t++)
        c->edits[n + t] = (net_edit_t){ NET_EDIT_ATTACH, c->s.kinds[t].index,
            p->id, state + c->s.kinds[t].at };
    return (c->s.types);
}

static uint32_t put_states(net_client_t *c)
{
    uint32_t n = 0;
    place_t *p = nullptr;

    for (uint32_t i = 0; i < c->s.count; i++) {
        p = &c->places[i];
        if (p->dirty && p->alive) {
            n += put_one(c, i, n);
            p->world = p->id;
        }
        p->dirty = false;
    }
    return (n);
}

int client_write(net_client_t *c, char *why)
{
    uint32_t n = put_ends(c);

    if (n && c->s.w.write(c->s.w.ud, c->identity, c->edits, n) == 1)
        return (replica_fail(why, "the world refused the despawns"));
    n = put_spawns(c);
    if (n && c->s.w.spawn_at(c->s.w.ud, c->ids, n))
        return (replica_fail(why, "the world refused the spawns"));
    n = put_states(c);
    if (n && c->s.w.write(c->s.w.ud, c->identity, c->edits, n) == 1)
        return (replica_fail(why, "the world refused the states"));
    return (0);
}
