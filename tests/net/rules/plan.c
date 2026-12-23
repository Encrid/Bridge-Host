/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "rules.h"

constexpr uint32_t CANDIDATES_MOST = 24;

static const char *const COUNT_TEXT = "count is %u: from 1 to %u";
static const char *const KIND_TEXT = "field %u: kind %u of %u bytes, scale %g";
static const char *const BYTES_TEXT = "field %u: bytes %u to %u, out of order "
    "or past %u";

static void trigger_field(rng_t *r, world_t *w, uint32_t i, uint64_t c)
{
    static const uint32_t BAD_INT[] = { 0, 3, 5, 6, 7, 16 };
    static const uint32_t BAD_FLOAT[] = { 0, 1, 2, 3, 16 };
    static const double BAD_SCALE[] = { 0.0, -1.0, INFINITY, -INFINITY };
    net_field_t *f = &w->fields[i];

    if (c == 2)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_INT,
            .size = BAD_INT[rng_below(r, 6)] };
    if (c == 3)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_FLOAT,
            .size = BAD_FLOAT[rng_below(r, 5)], .scale = 100.0 };
    if (c == 4)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_FLOAT,
            .size = rng_below(r, 2) ? 4 : 8, .scale = BAD_SCALE[rng_below(r,
            4)] };
    if (c == 5)
        *f = (net_field_t){ .offset = f->offset, .kind = NET_FIELD_BYTES };
    if (c == 6)
        *f = (net_field_t){ .offset = f->offset, .size = f->size,
            .kind = (enum net_field_kind)(rng_below(r, 2) ? 0 : 4
            + rng_below(r, 252)) };
}

static void trigger(rng_t *r, world_t *w, char *text)
{
    uint64_t c = rng_below(r, 9);
    uint32_t i = (uint32_t)rng_below(r, w->l.count);
    uint32_t last = w->l.count - 1;
    net_field_t *f = &w->fields[i];
    uint32_t from = 0;

    if (c == 7 && i == 0)
        c = 8;
    if (c <= 1)
        w->l.count = c ? NET_FIELDS_MOST + 1 + (uint32_t)rng_below(r, 1000)
            : 0;
    if (c <= 1) {
        (void)snprintf(text, NET_WHY_MOST, COUNT_TEXT, w->l.count,
            NET_FIELDS_MOST);
        return;
    }
    if (c <= 6) {
        trigger_field(r, w, i, c);
        (void)snprintf(text, NET_WHY_MOST, KIND_TEXT, i, f->kind, f->size,
            f->scale);
        return;
    }
    if (c == 7) {
        from = w->fields[i - 1].offset + w->fields[i - 1].size;
        f->offset = (uint32_t)rng_below(r, from);
    } else {
        f = &w->fields[last];
        i = last;
        w->l.size = f->offset + (uint32_t)rng_below(r, f->size);
    }
    (void)snprintf(text, NET_WHY_MOST, BYTES_TEXT, i, f->offset,
        f->offset + f->size, w->l.size);
}

static bool layout_one(rng_t *r, bool mutant, char *fault, world_t *w)
{
    char text[NET_WHY_MOST] = "";
    char why[NET_WHY_MOST] = "";
    net_field_t copy[NET_FIELDS_MOST];
    size_t most = 10;

    world_make(r, w, NET_FIELDS_MOST);
    for (uint32_t i = 0; i < w->l.count; i++)
        most += w->fields[i].kind == NET_FIELD_BYTES ? w->fields[i].size : 10;
    if (net_layout_check(&w->l, why) || net_delta_most(&w->l) != most)
        return (sprintf(fault, "a valid layout of %u fields: '%s', most %zu",
            w->l.count, why, net_delta_most(&w->l)), false);
    if (mutant)
        snprintf(text, sizeof(text), COUNT_TEXT, 0, NET_FIELDS_MOST);
    else
        trigger(r, w, text);
    memcpy(copy, w->fields, sizeof(copy));
    if (net_layout_check(&w->l, why) != NET_REFUSED || strcmp(why, text))
        return (sprintf(fault, "layout gives '%s', not '%s'", why, text),
            false);
    if (memcmp(copy, w->fields, sizeof(copy)))
        return (sprintf(fault, "a refused layout changed"), false);
    return (true);
}

bool rule_layout(rng_t *r, bool mutant, char *fault)
{
    static world_t w;

    for (uint32_t t = 0; t < RULES_TRIES / 2; t++)
        if (!layout_one(r, mutant, fault, &w))
            return (false);
    return (true);
}

static int key(const net_candidate_t *a, const net_candidate_t *b, bool rise)
{
    if (a->priority != b->priority)
        return ((a->priority < b->priority) != rise ? 1 : -1);
    if (a->id != b->id)
        return (a->id > b->id ? 1 : -1);
    if (a->bytes != b->bytes)
        return (a->bytes > b->bytes ? 1 : -1);
    if (a->importance != b->importance)
        return (a->importance > b->importance ? 1 : -1);
    if (a->last_sent != b->last_sent)
        return (a->last_sent > b->last_sent ? 1 : -1);
    return (0);
}

static bool same_items(const net_candidate_t *in, const net_candidate_t *out,
    uint32_t count)
{
    bool used[CANDIDATES_MOST] = {};
    uint32_t found = 0;

    for (uint32_t i = 0; i < count; i++)
        for (uint32_t j = 0; j < count; j++)
            if (!used[j] && in[j].id == out[i].id && in[j].bytes
                == out[i].bytes && in[j].importance == out[i].importance
                && in[j].last_sent == out[i].last_sent) {
                used[j] = true;
                found++;
                break;
            }
    return (found == count);
}

static uint64_t priority(const net_candidate_t *c, uint64_t step)
{
    uint64_t age = step > c->last_sent ? step - c->last_sent : 0;

    return ((age > UINT32_MAX ? UINT32_MAX : age) * c->importance);
}

static bool place_ok(const net_candidate_t *c, const net_budget_t *b,
    uint64_t *spent, uint32_t *room, uint32_t *open)
{
    uint32_t free = b->mtu - b->header;

    if (c->datagram == NET_TOO_LARGE)
        return (c->bytes > free);
    if (c->bytes > free)
        return (false);
    if (c->datagram == NET_HELD)
        return (*spent + b->header + c->bytes > b->budget);
    if (c->datagram == *open) {
        *spent += b->header;
        room[(*open)++] = free;
    }
    if (c->datagram >= *open || c->bytes > room[c->datagram])
        return (false);
    room[c->datagram] -= c->bytes;
    *spent += c->bytes;
    return (*spent <= b->budget);
}

static bool schedule_check(const net_candidate_t *in, net_candidate_t *out,
    uint32_t count, const net_budget_t *b, bool mutant, char *fault)
{
    uint32_t room[CANDIDATES_MOST] = {};
    uint64_t spent = 0;
    uint32_t open = 0;

    if (!same_items(in, out, count))
        return (sprintf(fault, "schedule lost or changed an entity"), false);
    for (uint32_t i = 0; i < count; i++) {
        if (out[i].priority != priority(&out[i], b->step))
            return (sprintf(fault, "entity %u: priority %llu", i,
                (unsigned long long)out[i].priority), false);
        if (i && key(&out[i - 1], &out[i], mutant) > 0)
            return (sprintf(fault, "entity %u: out of order", i), false);
        if (!place_ok(&out[i], b, &spent, room, &open))
            return (sprintf(fault, "entity %u of %u bytes: datagram %u, spent "
                "%llu", i, out[i].bytes, out[i].datagram,
                (unsigned long long)spent), false);
    }
    return (true);
}

static bool schedule_one(rng_t *r, bool mutant, char *fault)
{
    net_candidate_t in[CANDIDATES_MOST] = {};
    net_candidate_t out[CANDIDATES_MOST] = {};
    uint32_t count = 2 + (uint32_t)rng_below(r, CANDIDATES_MOST - 1);
    net_budget_t b = { .mtu = 20 + (uint32_t)rng_below(r, 200) };
    bool refused = rng_below(r, 4) == 0;
    int64_t sent = 0;
    int64_t want = 0;

    b.header = (uint32_t)rng_below(r, b.mtu);
    b.budget = (uint32_t)rng_below(r, 1000);
    b.step = rng_below(r, 4) ? rng_below(r, 100) : (1ULL << 33)
        + rng_below(r, 1ULL << 40);
    if (refused && rng_below(r, 2))
        b.mtu = NET_MTU_MOST + 1 + (uint32_t)rng_below(r, 1000);
    else if (refused)
        b.header = b.mtu + (uint32_t)rng_below(r, 10);
    for (uint32_t i = 0; i < count; i++)
        in[i] = (net_candidate_t){ .id = rng_below(r, 8),
            .importance = (uint32_t)rng_below(r, 4),
            .last_sent = rng_below(r, b.step + 2),
            .bytes = (uint32_t)rng_below(r, b.mtu + 10) };
    memcpy(out, in, sizeof(out));
    sent = net_schedule(out, count, &b);
    if (refused)
        return (sent == NET_REFUSED && !memcmp(in, out, sizeof(in)) ? true
            : (sprintf(fault, "schedule of mtu %u, header %u: %lld", b.mtu,
            b.header, (long long)sent), false));
    for (uint32_t i = 0; i < count; i++)
        want += out[i].datagram < NET_TOO_LARGE;
    if (sent != want)
        return (sprintf(fault, "schedule sent %lld, not %lld", (long long)sent,
            (long long)want), false);
    return (schedule_check(in, out, count, &b, mutant, fault));
}

bool rule_schedule(rng_t *r, bool mutant, char *fault)
{
    for (uint32_t t = 0; t < RULES_TRIES / 4; t++)
        if (!schedule_one(r, mutant, fault))
            return (false);
    return (true);
}
