/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "replica.h"
#include "rig.h"

constexpr uint32_t SEEDS_MOST = 4096;
constexpr uint32_t ROUNDS = 48;
constexpr uint32_t QUIET = 12;
constexpr uint32_t FAULTS = 14;
constexpr size_t GRAM = 64;

static uint64_t seeds[SEEDS_MOST];
static uint32_t nseeds;

static uint64_t next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

static uint32_t pick(uint64_t *x, uint32_t n)
{
    return ((uint32_t)(next(x) % n));
}

static rig_t *open_rig(const char *const *words, uint32_t count)
{
    rig_t *r = calloc(1, sizeof(*r));

    if (!r)
        return (nullptr);
    rig_defaults(r);
    for (uint32_t i = 0; i < count; i++)
        (void)rig_set(r, words[i]);
    if (rig_open(r))
        return (r);
    rig_close(r);
    free(r);
    return (nullptr);
}

static void close_rig(rig_t *r)
{
    rig_close(r);
    free(r);
}

static void say(rig_t *r, const char *fmt, uint32_t a, int b)
{
    char word[64];

    (void)snprintf(word, sizeof(word), fmt, a, b);
    (void)rig_op(r, word);
}

static void disturb(rig_t *r, uint64_t *x)
{
    pipe_t *p = &r->pipe;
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
    const uint32_t index = 100 + pick(x, 16);

    switch (pick(x, 6)) {
    case 0:
    case 1:
        say(r, "spawn:%u:%d", index, 1 + (int)pick(x, 99));
        break;
    case 2:
        say(r, "hp:%u:%d", index, (int)pick(x, 2001) - 1000);
        break;
    case 3:
        say(r, "x:%u:%d", index, (int)pick(x, 2001) - 1000);
        break;
    case 4:
        say(r, "kill:%u", index, 0);
        break;
    default:
        say(r, "loseacks:%u", pick(x, 3), 0);
        break;
    }
    if (pick(x, 2) == 0)
        return;
    (void)rig_op(r, "step");
    disturb(r, x);
    (void)rig_op(r, "pump");
    (void)rig_op(r, "apply");
}

static bool same(const fake_t *a, const fake_t *b, char *fault, size_t len)
{
    const fake_entity_t *e = nullptr;

    if (a->s.n != b->s.n)
        return (snprintf(fault, len, "server holds %u entities, client %u",
            a->s.n, b->s.n), false);
    for (uint32_t i = 0; i < a->s.n; i++) {
        e = fake_find((fake_t *)b, a->s.e[i].id);
        if (!e || e->body.hp != a->s.e[i].body.hp
            || e->body.x != a->s.e[i].body.x)
            return (snprintf(fault, len, "entity %llu differs on the client",
                (unsigned long long)a->s.e[i].id), false);
    }
    return (true);
}

static bool converge(uint64_t seed, bool late, char *fault, size_t len)
{
    static const char *const CONFIG[] = { "baselines=2", "baselines=4" };
    uint64_t x = seed * 0x9E37'79B9'7F4A'7C15ULL | 1;
    rig_t *r = open_rig(&CONFIG[seed % 2], 1);
    bool ok = false;

    if (!r)
        return (snprintf(fault, len, "the rig does not open"), false);
    for (uint32_t i = 0; i < ROUNDS; i++)
        round_of(r, &x);
    (void)rig_op(r, "loseacks:0");
    for (uint32_t i = 0; i < QUIET; i++) {
        (void)rig_op(r, "step");
        (void)rig_op(r, "pump");
        (void)rig_op(r, "apply");
    }
    if (late) {
        (void)rig_op(r, "spawn:115:1");
        say(r, "hp:%u:%d", 115, 5000);
    }
    ok = same(&r->world, &r->worlds[0], fault, len);
    close_rig(r);
    return (ok);
}

typedef struct {
    uint8_t b[GRAM];
    size_t len;
    char text[NET_WHY_MOST];
} gram_t;

static void header(gram_t *g, uint8_t count, uint64_t step)
{
    g->b[0] = 1;
    g->b[1] = 1;
    g->b[2] = count;
    g->b[3] = 0;
    put_u64(&g->b[4], step);
    g->len = STATE_HEADER;
}

static void entry(gram_t *g, uint64_t id, uint8_t base, int hp)
{
    uint8_t *at = &g->b[g->len];

    at[0] = ENTRY_STATE;
    put_u64(&at[1], id);
    at[9] = base;
    at[10] = 1;
    at[11] = 1;
    at[12] = (uint8_t)(hp * 2);
    g->len += 13;
}

static void fault_of(gram_t *g, uint32_t f, uint64_t *x)
{
    const uint64_t step = 1 + pick(x, 100);
    const uint32_t index = 100 + pick(x, 16);
    const uint64_t id = (uint64_t)1 << 32 | index;
    const uint32_t extra = 1 + pick(x, 8);
    uint32_t v = 0;

    header(g, 1, step);
    entry(g, id, 0, 1 + (int)pick(x, 60));
    switch (f) {
    case 0:
        g->len = pick(x, STATE_HEADER);
        (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds %zu bytes:"
            " a header needs 12", g->len);
        break;
    case 1:
        v = 2 + pick(x, 254);
        g->b[0] = (uint8_t)v;
        (void)snprintf(g->text, NET_WHY_MOST, "version %u: this part reads"
            " version 1", v);
        break;
    case 2:
        g->b[1] = KIND_ACKS;
        (void)snprintf(g->text, NET_WHY_MOST, "kind 2: a client takes states,"
            " of kind 1");
        break;
    case 3:
        g->b[2] = 0;
        g->len = STATE_HEADER;
        (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds 0 entries"
            " of step %llu: each from 1", (unsigned long long)step);
        break;
    case 4:
        put_u64(&g->b[4], 0);
        (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds 1 entries"
            " of step 0: each from 1");
        break;
    case 5:
        for (uint32_t i = 0; i < extra; i++)
            g->b[g->len++] = (uint8_t)next(x);
        (void)snprintf(g->text, NET_WHY_MOST, "the datagram holds %u bytes"
            " past its 1 entries", extra);
        break;
    case 6:
        g->b[2] = 2;
        entry(g, id, 0, 1 + (int)pick(x, 60));
        (void)snprintf(g->text, NET_WHY_MOST, "entry 1: id %llu comes twice",
            (unsigned long long)id);
        break;
    case 7:
        v = 3 + pick(x, 253);
        g->b[STATE_HEADER] = (uint8_t)v;
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: kind %u is no kind"
            " of entry", v);
        break;
    case 8:
        g->len = STATE_HEADER + 1 + pick(x, 8);
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: it ends past the"
            " datagram");
        break;
    case 9:
        g->len = STATE_HEADER + 9;
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: it ends inside a"
            " varint");
        break;
    case 10:
        v = (uint32_t)step + pick(x, 20);
        v = v > 127 ? 127 : v;
        g->b[STATE_HEADER + 9] = (uint8_t)v;
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: base step %u is not"
            " before step %llu", v, (unsigned long long)step);
        break;
    case 11:
        g->b[STATE_HEADER + 10] = 3;
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: mask 3 names a type"
            " past type 0");
        break;
    case 12:
        v = pick(x, 100);
        put_u64(&g->b[STATE_HEADER + 1], (uint64_t)1 << 32 | v);
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: id %llu is outside"
            " the range of 16 entities from index 100",
            (unsigned long long)((uint64_t)1 << 32 | v));
        break;
    default:
        g->b[g->len - 1] = 0x80;
        (void)snprintf(g->text, NET_WHY_MOST, "entry 0: type 0 holds a bad"
            " delta");
        break;
    }
}

static bool refuse(uint64_t seed, bool valid, char *fault, size_t len)
{
    uint64_t x = seed * 0x9E37'79B9'7F4A'7C15ULL | 1;
    rig_t *r = open_rig(nullptr, 0);
    char why[NET_WHY_MOST];
    gram_t g;
    uint64_t before = 0;
    bool ok = true;

    if (!r)
        return (snprintf(fault, len, "the rig does not open"), false);
    for (uint32_t i = 0; ok && i < 4 * FAULTS; i++) {
        g = (gram_t){};
        fault_of(&g, i % FAULTS, &x);
        if (valid)
            fault_of(&g, FAULTS, &x), g.b[g.len - 1] = 2;
        why[0] = '\0';
        before = rig_client_print(r->clients[0], &r->worlds[0]);
        if (!net_client_take(r->clients[0], (net_datagram_t){ g.b, g.len },
            why))
            ok = (snprintf(fault, len, "fault %u: taken", i % FAULTS), false);
        else if (strcmp(why, g.text))
            ok = (snprintf(fault, len, "fault %u: \"%s\", not \"%s\"",
                i % FAULTS, why, g.text), false);
        else if (rig_client_print(r->clients[0], &r->worlds[0]) != before)
            ok = (snprintf(fault, len, "fault %u: the state changed",
                i % FAULTS), false);
    }
    close_rig(r);
    return (ok);
}

static int run(int count, char **words)
{
    char fault[512];
    const bool mutant = count > 2;
    bool (*rule)(uint64_t, bool, char *, size_t) = nullptr;
    uint32_t bad = 0;

    if (count < 2)
        return (2);
    if (!strcmp(words[1], "converge"))
        rule = converge;
    if (!strcmp(words[1], "refuse"))
        rule = refuse;
    if (!rule)
        return (printf("rule %s: not known\n", words[1]), 2);
    for (uint32_t i = 0; i < nseeds; i++) {
        fault[0] = '\0';
        if (!rule(seeds[i], mutant, fault, sizeof(fault)) && ++bad)
            printf("seed %llu: %s\n", (unsigned long long)seeds[i], fault);
    }
    if (bad)
        return (1);
    printf("rule %s: %u seeds pass\n", words[1], nseeds);
    return (0);
}

int main(int argc, char **argv)
{
    FILE *f = argc > 1 ? fopen(argv[1], "r") : nullptr;
    unsigned long long seed = 0;

    if (!f)
        return (printf("usage: rules_replica <seeds file>\n"), 2);
    while (nseeds < SEEDS_MOST && fscanf(f, "%llu", &seed) == 1)
        seeds[nseeds++] = seed;
    (void)fclose(f);
    if (!nseeds)
        return (printf("the seeds file holds no seed\n"), 2);
    return (rows_run(run));
}
