/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "replica.h"

static bool check_client(const net_client_config_t *c, const net_world_t *w,
    const net_transport_t *t, char *why)
{
    const int calls = (w->find_type != nullptr) + (w->spawn_at != nullptr)
        + (w->write != nullptr) + (t->send != nullptr)
        + (t->receive != nullptr);

    if (calls != 5)
        return (replica_say(why, "the world or the transport lacks a call of "
            "the client"));
    if (!c->identity)
        return (replica_say(why, "the client names no module"));
    if (c->history > NET_HISTORY_MOST || !c->input_bytes != !c->history)
        return (replica_say(why, "input_bytes is %u and history is %u: both 0, "
            "or history from 1 to %u", c->input_bytes, c->history,
            NET_HISTORY_MOST));
    return (true);
}

static wide_t client_bytes(const net_client_t *c)
{
    const shape_t *h = &c->s;
    wide_t place = sizeof(place_t) + sizeof(uint64_t);

    place += (wide_t)h->baselines * (sizeof(uint64_t) + h->record);
    place += (wide_t)h->types * sizeof(net_edit_t);
    return (h->count * place + (wide_t)c->history
        * (sizeof(uint64_t) + c->input_bytes) + 2 * h->mtu + 2 * h->record);
}

static bool take_memory(net_client_t *c, const char *identity)
{
    c->identity = malloc(strlen(identity) + 1);
    if (c->identity)
        memcpy(c->identity, identity, strlen(identity) + 1);
    c->places = calloc(c->s.count, sizeof(place_t));
    c->rings = calloc((size_t)c->s.count * c->s.baselines,
        sizeof(uint64_t) + c->s.record);
    c->edits = calloc((size_t)c->s.count * c->s.types, sizeof(net_edit_t));
    c->ids = calloc(c->s.count, sizeof(uint64_t));
    c->inputs = calloc(c->history, c->input_bytes);
    c->input_steps = calloc(c->history, sizeof(uint64_t));
    return (c->identity && c->places && c->rings && c->edits && c->ids
        && (!c->history || (c->inputs && c->input_steps))
        && shape_room(&c->s));
}

net_client_t *net_client_open(const net_client_config_t *c,
    const net_world_t *w, const net_transport_t *t, char *why)
{
    net_client_t *n = nullptr;
    bool shaped = false;

    if (!check_client(c, w, t, why))
        return (nullptr);
    n = calloc(1, sizeof(*n));
    if (n) {
        *n = (net_client_t){ .server = c->server,
            .input_bytes = c->input_bytes, .history = c->history };
        n->s.t = *t;
        n->s.memory = c->memory ? c->memory : NET_REPLICA_MEMORY_DEFAULT;
        shaped = shape_open(&n->s, &c->replica, w, why)
            && shape_bound(client_bytes(n), &n->s, 0, why);
    }
    if (shaped && take_memory(n, c->identity))
        return (n);
    if (shaped || !n)
        (void)replica_say(why, "no memory");
    net_client_close(n);
    return (nullptr);
}

void net_client_close(net_client_t *c)
{
    if (!c)
        return;
    free(c->identity);
    free(c->places);
    free(c->rings);
    free(c->edits);
    free(c->ids);
    free(c->inputs);
    free(c->input_steps);
    shape_close(&c->s);
    free(c);
}
