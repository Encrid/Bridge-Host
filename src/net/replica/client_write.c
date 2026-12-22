/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"

static bool wants(const place_t *p, uint32_t phase)
{
    if (!p->dirty)
        return (false);
    if (phase == 0)
        return (p->world && (!p->alive || p->world != p->id));
    return (p->alive && (phase == 2 || p->world != p->id));
}

static uint32_t put_one(net_client_t *c, uint32_t i, uint32_t phase,
    uint32_t n)
{
    const place_t *p = &c->places[i];
    const uint8_t *state = phase == 2 ? client_blend(c, i) : nullptr;

#ifdef NET_CUT_KEEP_EARLY
    if (phase == 2)
        client_blend_keep(c, i);
#endif
    if (phase == 0)
        c->edits[n] = (net_edit_t){ NET_EDIT_DESTROY, 0, p->world, nullptr };
    if (phase == 1)
        c->ids[n] = p->id;
    for (uint32_t t = 0; phase == 2 && t < c->s.types; t++)
        c->edits[n + t] = (net_edit_t){ NET_EDIT_ATTACH, c->s.kinds[t].index,
            p->id, state + c->s.kinds[t].at };
    return (phase == 2 ? c->s.types : 1);
}

static uint32_t put_edits(net_client_t *c, uint32_t phase)
{
    uint32_t n = 0;

    for (uint32_t i = 0; i < c->s.count; i++)
        if (wants(&c->places[i], phase))
            n += put_one(c, i, phase, n);
    return (n);
}

static void commit(net_client_t *c, uint32_t phase)
{
    place_t *p = nullptr;

    for (uint32_t i = 0; i < c->s.count; i++) {
        p = &c->places[i];
        if (phase == 0 && wants(p, 0))
            p->world = 0;
        if (phase == 1 && wants(p, 1))
            p->world = p->id;
        if (phase == 2 && wants(p, 2))
            client_blend_keep(c, i);
        if (phase == 2)
            p->dirty = false;
    }
}

int client_write(net_client_t *c, char *why)
{
    static const char *const WHAT[] = { "despawns", "spawns", "states" };
    uint32_t n = 0;
    int got = 0;

    for (uint32_t phase = 0; phase < 3; phase++) {
        n = put_edits(c, phase);
        if (n && phase == 1)
            got = c->s.w.spawn_at(c->s.w.ud, c->ids, n) != 0;
        else if (n)
            got = c->s.w.write(c->s.w.ud, c->identity, c->edits, n) == 1;
        if (got)
            return (replica_fail(why, "the world refused the %s",
                WHAT[phase]));
        commit(c, phase);
    }
    return (0);
}
