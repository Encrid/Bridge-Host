/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bridge_host_manifest.h"
#include "rows.h"

constexpr size_t IMAGE_MOST = 4'096;
constexpr int SEEDS_MOST = 1'024;
constexpr int REFUSALS = 12;

typedef struct {
    uint64_t state;
} gen_t;

typedef struct {
    unsigned char bytes[IMAGE_MOST];
    size_t len;
    size_t name_at;
    size_t text_at;
    size_t text_len;
    const char *backend;
} image_t;

typedef struct {
    char text[512];
    size_t len;
    char identity[160];
    char config[24];
    char settings[24];
    int64_t abi;
    bool pinned;
    bool reloadable;
    size_t abi_at;
    size_t colon_at;
} said_t;

static const char *const WHY[REFUSALS] = {
    "neither a wasm module nor a library", "no manifest",
    "its manifest has a word with no zero byte at its end",
    "its manifest is empty", "states no abi",
    "its manifest does not begin with who it is",
    "its identity has more than 127 bytes", "states pinned twice",
    "states a pinned that cannot be", "states a abi that cannot be",
    "states a abi that cannot be", "states no abi"
};

static uint64_t seeds[SEEDS_MOST];
static int seed_count;

static uint64_t next(gen_t *g)
{
    g->state ^= g->state << 13;
    g->state ^= g->state >> 7;
    g->state ^= g->state << 17;
    return (g->state);
}

static uint64_t below(gen_t *g, uint64_t n)
{
    return (next(g) % n);
}

static void put(unsigned char *b, size_t at, uint64_t n, int width)
{
    for (int i = 0; i < width; i++)
        b[at + (size_t)i] = (unsigned char)(n >> (8 * i));
}

static void word(said_t *s, const char *w)
{
    size_t n = strlen(w);

    memcpy(s->text + s->len, w, n + 1);
    s->len += n + 1;
}

static void letters(gen_t *g, char *out, size_t n)
{
    for (size_t i = 0; i < n; i++)
        out[i] = (char)('a' + below(g, 26));
    out[n] = '\0';
}

/* fault: 6 identity of 128 bytes, 7 pinned twice, 8 pinned=yes,
** 9 abi past 2^32 - 1, 10 abi=-1, 11 abi=0, else none */
static void say(gen_t *g, said_t *s, int fault)
{
    char w[200];
    size_t name = fault == 6 ? 128 : 3 + below(g, 125);
    bool cut = below(g, 2);

    *s = (said_t){ .abi = 1 + (int64_t)below(g, UINT32_MAX) };
    if (cut)
        name = fault == 6 ? 128 : 127;
    letters(g, s->identity, name);
    s->colon_at = 1;
    s->identity[1] = ':';
    s->identity[name - 2] = '@';
    word(s, s->identity);
    if (fault == 9)
        s->abi = (int64_t)UINT32_MAX + 1;
    if (fault == 10)
        s->abi = -1;
    if (fault == 11)
        s->abi = 0;
    if (below(g, 2) && fault != 9 && fault != 10) {
        snprintf(w, sizeof(w), "abi=%" PRId64, s->abi);
        s->abi_at = s->len;
        word(s, w);
    }
    if (below(g, 2)) {
        letters(g, s->config, 1 + below(g, 20));
        snprintf(w, sizeof(w), "config=%s", s->config);
        word(s, w);
    }
    if (below(g, 2)) {
        letters(g, s->settings, 1 + below(g, 20));
        snprintf(w, sizeof(w), "settings=%s", s->settings);
        word(s, w);
    }
    s->pinned = below(g, 2);
    s->reloadable = below(g, 2);
    word(s, fault == 8 ? "pinned=yes"
        : s->pinned ? "pinned=true" : "pinned=false");
    if (fault == 7)
        word(s, "pinned=true");
    word(s, s->reloadable ? "reloadable=true" : "reloadable=false");
    if (!s->abi_at) {
        snprintf(w, sizeof(w), "abi=%" PRId64, s->abi);
        s->abi_at = s->len;
        word(s, w);
    }
}

static void fill(gen_t *g, unsigned char *b, size_t n)
{
    for (size_t i = 0; i < n; i++)
        b[i] = (unsigned char)next(g);
}

static void make_pe(gen_t *g, image_t *im, const said_t *s)
{
    size_t pe = 0x40 + 8 * below(g, 4);
    size_t optional = 8 * below(g, 3);
    size_t before = below(g, 3);
    size_t table = pe + 24 + optional;
    size_t bridge = table + 40 * before;
    size_t at = bridge + 40 + 8 * below(g, 3);

    im->backend = "native";
    memcpy(im->bytes, "MZ", 2);
    put(im->bytes, 0x3c, pe, 4);
    memcpy(im->bytes + pe, "PE\0\0", 4);
    put(im->bytes, pe + 6, before + 1, 2);
    put(im->bytes, pe + 20, optional, 2);
    for (size_t i = 0; i < before; i++)
        memcpy(im->bytes + table + 40 * i, ".text\0\0\0", 8);
    memcpy(im->bytes + bridge, ".bridge\0", 8);
    im->name_at = bridge + 6;
    put(im->bytes, bridge + 8, s->len + (below(g, 2) ? below(g, 64) : 0), 4);
    put(im->bytes, bridge + 16, s->len, 4);
    if (below(g, 2)) {
        put(im->bytes, bridge + 8, s->len, 4);
        put(im->bytes, bridge + 16, s->len + below(g, 64), 4);
    }
    put(im->bytes, bridge + 20, at, 4);
    im->text_at = at;
}

static void make_elf(gen_t *g, image_t *im, const said_t *s)
{
    static const char names[] = "\0.text\0.bridge";
    size_t before = below(g, 3);
    size_t count = before + 3;
    size_t table = 0x40 + sizeof(names) + below(g, 8);
    size_t bridge = table + 64 * (count - 1);

    im->backend = "native";
    memcpy(im->bytes, "\x7f" "ELF\x02\x01", 6);
    put(im->bytes, 0x28, table, 8);
    put(im->bytes, 0x3c, count, 2);
    put(im->bytes, 0x3e, 1, 2);
    memcpy(im->bytes + 0x40, names, sizeof(names));
    put(im->bytes, table + 64 + 24, 0x40, 8);
    for (size_t i = 0; i < before; i++)
        put(im->bytes, table + 64 * (2 + i), 1, 4);
    put(im->bytes, bridge, 7, 4);
    im->name_at = 0x40 + 7 + 6;
    im->text_at = bridge + 64 + below(g, 8);
    put(im->bytes, bridge + 24, im->text_at, 8);
    put(im->bytes, bridge + 32, s->len, 8);
}

static void make_macho(gen_t *g, image_t *im, const said_t *s)
{
    size_t before = below(g, 3);
    size_t command = 32;

    im->backend = "native";
    memcpy(im->bytes, "\xcf\xfa\xed\xfe", 4);
    put(im->bytes, 16, before + 1, 4);
    for (size_t i = 0; i < before; i++) {
        put(im->bytes, command, 1, 4);
        put(im->bytes, command + 4, 8 + 8 * below(g, 4), 4);
        command += im->bytes[command + 4];
    }
    put(im->bytes, command, 0x19, 4);
    put(im->bytes, command + 4, 72 + 80, 4);
    put(im->bytes, command + 64, 1, 4);
    memcpy(im->bytes + command + 72, ".bridge\0", 8);
    memcpy(im->bytes + command + 72 + 16, "__TEXT\0", 7);
    im->name_at = command + 72 + 6;
    im->text_at = command + 72 + 80 + below(g, 8);
    put(im->bytes, command + 72 + 40, s->len, 8);
    put(im->bytes, command + 72 + 48, im->text_at, 4);
}

static size_t leb(unsigned char *b, size_t at, size_t n)
{
    do {
        b[at++] = (unsigned char)((n & 0x7f) | (n > 0x7f ? 0x80 : 0));
        n >>= 7;
    } while (n);
    return (at);
}

static void make_wasm(gen_t *g, image_t *im, const said_t *s)
{
    size_t at = 8;
    size_t size = 0;

    im->backend = "wasm";
    memcpy(im->bytes, "\0asm\1\0\0\0", 8);
    for (uint64_t i = below(g, 3); i > 0; i--) {
        size = below(g, 200);
        im->bytes[at++] = (unsigned char)(1 + below(g, 11));
        at = leb(im->bytes, at, size);
        fill(g, im->bytes + at, size);
        at += size;
    }
    im->bytes[at++] = 0;
    at = leb(im->bytes, at, 16 + s->len);
    at = leb(im->bytes, at, 15);
    memcpy(im->bytes + at, "bridge:manifest", 15);
    im->name_at = at + 14;
    im->text_at = at + 15;
}

static void make(gen_t *g, image_t *im, const said_t *s)
{
    static void (*const MAKE[4])(gen_t *, image_t *, const said_t *) = {
        make_pe, make_elf, make_macho, make_wasm };

    memset(im, 0, sizeof(*im));
    MAKE[below(g, 4)](g, im, s);
    memcpy(im->bytes + im->text_at, s->text, s->len);
    im->text_len = s->len;
    im->len = im->text_at + s->len;
}

static bool same(const manifest_t *m, const said_t *s, const image_t *im)
{
    return (!strcmp(m->identity, s->identity) && m->abi == s->abi
        && !strcmp(m->config, s->config) && !strcmp(m->settings, s->settings)
        && m->pinned == s->pinned && m->reloadable == s->reloadable
        && !strcmp(m->backend, im->backend));
}

static const char *read_copy(const image_t *im, size_t len, manifest_t *m)
{
    unsigned char *copy = malloc(len ? len : 1);
    const char *why = nullptr;

    if (!copy)
        return ("no memory");
    memcpy(copy, im->bytes, len);
    why = manifest_read(copy, len, m);
    if (!why) {
        static char keep[3][200];

        snprintf(keep[0], sizeof(keep[0]), "%s", m->identity);
        snprintf(keep[1], sizeof(keep[1]), "%s", m->config);
        snprintf(keep[2], sizeof(keep[2]), "%s", m->settings);
        m->identity = keep[0];
        m->config = keep[1];
        m->settings = keep[2];
    }
    free(copy);
    return (why);
}

static bool rule_read(gen_t *g, uint64_t seed, bool mutant)
{
    said_t s;
    image_t im;
    manifest_t m;
    const char *why;

    say(g, &s, 0);
    make(g, &im, &s);
    why = read_copy(&im, im.len - (mutant ? 1 : 0), &m);
    if (why || !same(&m, &s, &im))
        return (printf("seed %" PRIu64 ": %s image reads '%s'\n", seed,
            im.backend, why ? why : m.identity), false);
    return (true);
}

static bool rule_cut(gen_t *g, uint64_t seed, bool mutant)
{
    said_t s;
    image_t im;
    manifest_t m;
    const char *why;

    say(g, &s, 0);
    make(g, &im, &s);
    for (size_t cut = 0; cut <= im.len; cut++) {
        why = read_copy(&im, cut, &m);
        if (cut + (mutant ? 1 : 0) >= im.len && (why || !same(&m, &s, &im)))
            return (printf("seed %" PRIu64 ": cut %zu of %zu is not read\n",
                seed, cut, im.len), false);
        if (cut + (mutant ? 1 : 0) < im.len && (!why || m.identity[0]))
            return (printf("seed %" PRIu64 ": cut %zu of %zu is read\n",
                seed, cut, im.len), false);
    }
    return (true);
}

static void trigger(image_t *im, const said_t *s, int fault)
{
    unsigned char *text = im->bytes + im->text_at;

    if (fault == 0)
        im->bytes[1] = 'X';
    if (fault == 1)
        im->bytes[im->name_at]++;
    if (fault == 2)
        text[s->len - 1] = 'x';
    if (fault == 3)
        text[0] = '\0';
    if (fault == 4)
        text[s->abi_at + 2] = 'j';
    if (fault == 5)
        text[s->colon_at] = '_';
}

static bool rule_refuse(gen_t *g, uint64_t seed, bool mutant)
{
    said_t s;
    image_t im;
    manifest_t m;
    const char *why;

    for (int fault = 0; fault < REFUSALS; fault++) {
        say(g, &s, mutant ? -1 : fault);
        make(g, &im, &s);
        if (!mutant)
            trigger(&im, &s, fault);
        why = read_copy(&im, im.len, &m);
        if (!why || strcmp(why, WHY[fault]))
            return (printf("seed %" PRIu64 ": refusal %d gives '%s'\n", seed,
                fault, why ? why : "(read)"), false);
    }
    return (true);
}

static int run(int count, char **given)
{
    static const struct {
        const char *name;
        bool (*check)(gen_t *, uint64_t, bool);
    } RULES[] = { { "read", rule_read }, { "cut", rule_cut },
        { "refuse", rule_refuse } };
    gen_t g;

    for (size_t r = 0; r < sizeof(RULES) / sizeof(RULES[0]); r++) {
        if (count < 2 || strcmp(given[1], RULES[r].name))
            continue;
        for (int i = 0; i < seed_count; i++) {
            g.state = seeds[i] * 2 + 1;
            if (!RULES[r].check(&g, seeds[i], count > 2))
                return (1);
        }
        printf("rule %s: %d seeds pass\n", RULES[r].name, seed_count);
        return (0);
    }
    printf("no rule: %s\n", count < 2 ? "" : given[1]);
    return (1);
}

int main(int argc, char **argv)
{
    FILE *file = argc > 1 ? fopen(argv[1], "r") : nullptr;
    unsigned long long seed = 0;

    if (!file)
        return (printf("no seeds file\n"), 1);
    while (seed_count < SEEDS_MOST && fscanf(file, "%llu", &seed) == 1)
        seeds[seed_count++] = seed;
    fclose(file);
    return (rows_run(run));
}
