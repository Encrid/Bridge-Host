/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "replica.h"
#include "room.h"

static const char *const PARTS[] = { "the spots", "the records of now",
    "the seats", "the base records", "the rings of the states",
    "the candidates", "the tables", "the changes", nullptr };

static bool check_server(const net_server_config_t *c, const net_world_t *w,
    const net_transport_t *t, char *why)
{
    const int calls = (w->read_tick != nullptr) + (w->find_type != nullptr)
        + (w->read_changes != nullptr) + (w->list_tables != nullptr)
        + (w->read_column != nullptr) + (t->send != nullptr)
        + (t->receive != nullptr);

    if (calls != 7)
        return (replica_say(why, "the world or the transport lacks a call of "
            "the server"));
    if (!c->clients || c->clients > NET_PEERS_MOST)
        return (replica_say(why, "clients is %u: from 1 to %u", c->clients,
            NET_PEERS_MOST));
    if (!c->tables || !c->changes || !c->importance)
        return (replica_say(why, "tables is %u, changes is %u and importance "
            "is %u: each from 1", c->tables, c->changes, c->importance));
    return (true);
}

static wide_t server_bytes(const net_server_t *s)
{
    const shape_t *h = &s->s;
    wide_t seat = sizeof(seat_t) + (wide_t)h->record;
    wide_t bytes = sizeof(net_server_t) + (wide_t)h->count
        * (sizeof(spot_t) + (wide_t)h->record + sizeof(net_candidate_t));

    seat += (wide_t)h->baselines * (sizeof(uint64_t) + (wide_t)h->record);
    bytes += (wide_t)s->c.clients * (wide_t)h->count * seat;
    bytes += (wide_t)s->c.tables * sizeof(net_table_t);
    bytes += (wide_t)s->c.changes * sizeof(net_changed_t);
    return (bytes + (wide_t)2 * h->mtu + (wide_t)2 * h->record);
}

static bool take_memory(net_server_t *s, char *why)
{
    const size_t seats = (size_t)s->c.clients * s->s.count;

    s->spots = calloc(s->s.count, sizeof(spot_t));
    s->now = calloc(s->s.count, s->s.record);
    s->seats = calloc(seats, sizeof(seat_t));
    s->base = calloc(seats, s->s.record);
    s->rings = calloc(seats * s->s.baselines,
        sizeof(uint64_t) + s->s.record);
    s->candidates = calloc(s->s.count, sizeof(net_candidate_t));
    s->tables = calloc(s->c.tables, sizeof(net_table_t));
    s->changes = calloc(s->c.changes, sizeof(net_changed_t));
    return (net_room(why, (const void *[]){ s->spots, s->now, s->seats,
        s->base, s->rings, s->candidates, s->tables, s->changes }, nullptr,
        PARTS) && shape_room(&s->s, why));
}

net_server_t *net_server_open(const net_server_config_t *c,
    const net_world_t *w, const net_transport_t *t, char *why)
{
    net_server_t *s = nullptr;
    bool shaped = false;

    if (!check_server(c, w, t, why))
        return (nullptr);
    s = calloc(1, sizeof(*s));
    if (s) {
        s->c = *c;
        s->s.t = *t;
        s->s.memory = c->memory;
        shaped = shape_open(&s->s, &c->replica, w, why)
            && shape_budget(&s->s, c->budget, why)
            && shape_bound(server_bytes(s), &s->s, c->clients, why);
    }
    if (shaped && take_memory(s, why))
        return (s);
    if (!s)
        (void)replica_say(why, "no memory for the server");
    net_server_close(s);
    return (nullptr);
}

void net_server_close(net_server_t *s)
{
    if (!s)
        return;
    free(s->spots);
    free(s->now);
    free(s->seats);
    free(s->base);
    free(s->rings);
    free(s->candidates);
    free(s->tables);
    free(s->changes);
    shape_close(&s->s);
    free(s);
}
