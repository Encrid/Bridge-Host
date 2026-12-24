/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "replica.h"
#include "room.h"

static const char *const PARTS[] = { "the name of the module", "the places",
    "the saved places", "the rings of the states", "the edits", "the ids",
    "the marks", "the inputs", "the steps of the inputs",
    "the blended records", nullptr };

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
    return (client_check_blend(c, why));
}

static wide_t client_bytes(const net_client_t *c,
    const net_client_config_t *config)
{
    const shape_t *h = &c->s;
    wide_t place = 2 * sizeof(place_t) + 2 * sizeof(uint64_t);
    wide_t bytes = sizeof(net_client_t) + strlen(config->identity)
        + (wide_t)1;

    place += (wide_t)h->baselines * (sizeof(uint64_t) + h->record);
    place += (wide_t)h->types * sizeof(net_edit_t);
    bytes += (wide_t)h->count * place;
    bytes += (wide_t)c->history * (sizeof(uint64_t) + c->input_bytes);
    bytes += config->blend > 0.0 ? (wide_t)2 * h->count * h->record : 0;
    return (bytes + (wide_t)2 * h->mtu + (wide_t)2 * h->record);
}

static bool take_memory(net_client_t *c, const char *identity,
    double blend, char *why)
{
    c->blend = blend;
    c->identity = malloc(strlen(identity) + 1);
    if (c->identity)
        memcpy(c->identity, identity, strlen(identity) + 1);
    c->places = calloc(c->s.count, sizeof(place_t));
    c->saved = calloc(c->s.count, sizeof(place_t));
    c->rings = calloc(net_times(c->s.count, c->s.baselines),
        sizeof(uint64_t) + c->s.record);
    c->edits = calloc(net_times(c->s.count, c->s.types), sizeof(net_edit_t));
    c->ids = calloc(c->s.count, sizeof(uint64_t));
    c->marks = calloc(c->s.count, sizeof(uint64_t));
    c->inputs = calloc(c->history, c->input_bytes);
    c->input_steps = calloc(c->history, sizeof(uint64_t));
    if (c->blend > 0.0)
        c->blended = calloc(c->s.count, (size_t)2 * c->s.record);
    return (net_room(why, (const void *[]){ c->identity, c->places,
        c->saved, c->rings, c->edits, c->ids, c->marks, c->inputs,
        c->input_steps, c->blended }, (const bool[10]){ [7] = !c->history,
        [8] = !c->history, [9] = c->blend <= 0.0 }, PARTS)
        && shape_room(&c->s, why));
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
        *n = (net_client_t){ .taken = c->start, .server = c->server,
            .input_bytes = c->input_bytes, .history = c->history,
            .window = c->window ? c->window : NET_REPLICA_WINDOW_DEFAULT };
        n->s = (shape_t){ .t = *t, .memory = c->memory };
        shaped = client_shape(n, c, w, why) && client_check_edits(n, why)
            && shape_bound(client_bytes(n, c), &n->s, 0, why);
    }
    if (shaped && take_memory(n, c->identity, c->blend, why))
        return (n);
    if (!n)
        (void)replica_say(why, "no memory for the client");
    net_client_close(n);
    return (nullptr);
}

void net_client_close(net_client_t *c)
{
    if (!c)
        return;
    free(c->identity);
    free(c->places);
    free(c->saved);
    free(c->marks);
    free(c->rings);
    free(c->edits);
    free(c->ids);
    free(c->inputs);
    free(c->input_steps);
    free(c->blended);
    shape_close(&c->s);
    free(c);
}
