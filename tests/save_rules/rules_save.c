/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "world.h"

constexpr int RULE_SEEDS = 64;
constexpr int RULE_TRIALS = 24;

typedef struct {
    uint64_t seeds[RULE_SEEDS];
    int count;
    int pad;
} seeds_t;

static seeds_t g_seeds;

static uint64_t next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

static bool read_seeds(const char *path)
{
    FILE *f = fopen(path, "r");
    unsigned long long s;

    if (!f)
        return (false);
    g_seeds.count = 0;
    while (g_seeds.count < RULE_SEEDS && fscanf(f, "%llu", &s) == 1)
        g_seeds.seeds[g_seeds.count++] = s ? s : 1;
    (void)fclose(f);
    return (g_seeds.count > 0);
}

static uint32_t cell_size(const world_t *w, uint32_t type)
{
    const bridge_declared_t *d = w->types[type].described[0].at;

    return (d ? d->size : 0);
}

static void spoil_bytes(uint64_t *x, uint8_t *at, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
        at[i] = (uint8_t)next(x);
}

/* A generated world: the types of the "lists" shape, each plain value,
** each list item and each toggle bit from the generator. */
static void make_world(world_t *w, uint64_t *x)
{
    *w = (world_t){};
    (void)world_shape(w, "lists");
    world_fill(w);
    spoil_bytes(x, w->rows[0][0].cell, 16);
    spoil_bytes(x, w->rows[0][1].cell, 16);
    w->rows[0][0].on = next(x) & 1;
    w->rows[0][1].on = next(x) & 1;
    spoil_bytes(x, w->rows[3][0].cell, cell_size(w, 3));
    spoil_bytes(x, w->rows[4][0].cell, cell_size(w, 4));
    w->rows[2][0].cell[13] = (uint8_t)next(x);
    w->rows[2][1].cell[13] = (uint8_t)next(x);
    for (uint32_t i = 0; i < 3; i++)
        w->arena[i] = (char)('a' + next(x) % 26);
    spoil_bytes(x, (uint8_t *)w->arena + 8, 6);
    spoil_bytes(x, (uint8_t *)w->arena + 16, 12);
}

static const world_row_t *find_row(const world_t *w, uint32_t type,
    const world_row_t *want, bool keep)
{
    for (uint32_t r = 0; r < w->counts[type]; r++) {
        const world_row_t *row = &w->rows[type][r];

        if (keep && row->id != want->id)
            continue;
        if (!memcmp(row->cell, want->cell, cell_size(w, type)))
            return (row);
    }
    return (nullptr);
}

/* Each plain value of the source is in the target: same bytes, same bit. */
static const char *same_values(const world_t *from, const world_t *into,
    bool keep)
{
    static const uint32_t PLAIN[] = { 0, 3, 4 };

    for (uint32_t k = 0; k < 3; k++) {
        uint32_t type = PLAIN[k];

        if (into->counts[type] != from->counts[type])
            return ("a type has another count of rows");
        for (uint32_t r = 0; r < from->counts[type]; r++) {
            const world_row_t *got = find_row(into, type,
                &from->rows[type][r], keep);

            if (!got)
                return ("a value does not round-trip");
            if (type == 0 && got->on != from->rows[0][r].on)
                return ("a toggle bit does not round-trip");
        }
    }
    for (uint32_t r = 0; r < from->counts[2]; r++) {
        bool found = false;

        for (uint32_t i = 0; i < into->counts[2]; i++)
            found |= !memcmp(into->rows[2][i].cell + 8,
                from->rows[2][r].cell + 8, 8);
        if (!found)
            return ("an enum, a bitmask or a byte does not round-trip");
    }
    return (nullptr);
}

static size_t write_world(world_t *w, uint8_t *bytes, const char **fault)
{
    save_source_t s = world_get_source(w);
    uint8_t again[SAVE_ROOM];
    size_t size = save_size(&s);
    size_t len;

    *fault = nullptr;
    if (!size)
        return (*fault = "the source gives a size of 0", 0);
    if (save_write(&s, bytes, size - 1))
        *fault = "a write into size - 1 does not give 0";
    len = save_write(&s, bytes, SAVE_ROOM);
    if (!*fault && len != size)
        *fault = "save_size is not the length of save_write";
    if (!*fault && (save_write(&s, again, SAVE_ROOM) != len
        || memcmp(again, bytes, len)))
        *fault = "the write is not deterministic";
    return (len);
}

static int load_into(world_t *into, const uint8_t *bytes, size_t len,
    uint32_t ids, save_result_t *r)
{
    save_target_t t = world_get_target(into);
    save_load_config_t c = { .bytes = bytes, .len = len, .ids = ids };

    *r = (save_result_t){};
    return (save_load(&t, &c, r));
}

static const char *seed_roundtrip(uint64_t x, bool mutant)
{
    static test_t t;
    const char *fault;
    static save_result_t r;
    bool keep = next(&x) & 1;

    make_world(&t.from, &x);
    t.len = write_world(&t.from, t.bytes, &fault);
    if (fault)
        return (fault);
    t.into = (world_t){};
    (void)world_shape(&t.into, "lists");
    if (load_into(&t.into, t.bytes, t.len,
        keep ? SAVE_KEEP_IDS : SAVE_NEW_IDS, &r))
        return (r.why[0] ? r.why : "the load refuses");
    if (mutant)
        t.from.rows[3][0].cell[next(&x) % 16] ^= 1;
    return (same_values(&t.from, &t.into, keep));
}

static const char *seed_only(uint64_t x, bool mutant)
{
    static test_t t;
    const char *fault;
    static save_result_t r;
    save_source_t s;
    uint64_t pick = next(&x) & 1 ? 9 : 12;

    make_world(&t.from, &x);
    s = world_get_source(&t.from);
    t.only[0] = pick;
    s.only = mutant ? nullptr : t.only;
    s.only_count = mutant ? 0 : 1;
    t.len = save_write(&s, t.bytes, SAVE_ROOM);
    if (!t.len)
        return ("a save of chosen ids gives a size of 0");
    t.into = (world_t){};
    (void)world_shape(&t.into, "lists");
    if (load_into(&t.into, t.bytes, t.len, SAVE_KEEP_IDS, &r))
        return (r.why);
    fault = r.entities == 1 ? nullptr : "the save holds another id";
    for (uint32_t type = 0; !fault && type < t.into.type_count; type++)
        for (uint32_t i = 0; i < t.into.counts[type]; i++)
            if (t.into.rows[type][i].id != pick)
                fault = "the save holds an id that is not chosen or a singleton";
    return (fault);
}

/* A cut or a flip of any byte is refused, and the target is unchanged.
** Bytes past len never change the result. */
static const char *seed_damage(uint64_t x, bool mutant)
{
    static test_t t;
    static world_t clean;
    static world_t loaded;
    static uint8_t copy[SAVE_ROOM];
    const char *fault;
    static save_result_t r;
    save_result_t again;

    make_world(&t.from, &x);
    t.len = write_world(&t.from, t.bytes, &fault);
    if (fault)
        return (fault);
    clean = (world_t){};
    (void)world_shape(&clean, "lists");
    for (int i = 0; i < RULE_TRIALS; i++) {
        size_t len = t.len;
        int failed;

        memcpy(copy, t.bytes, t.len);
        if (next(&x) & 1)
            len = next(&x) % t.len;
        else
            copy[next(&x) % t.len] ^= mutant ? 0 : (uint8_t)(1 + next(&x) % 255);
        t.into = clean;
        failed = load_into(&t.into, copy, len, SAVE_KEEP_IDS, &r);
        if (!failed && !(mutant && len == t.len))
            return ("a damaged save loads");
        if (failed && memcmp(&t.into, &clean, sizeof(clean)))
            return ("a refused load changes the target");
        if (!failed)
            return ("a damaged save loads");
    }
    memcpy(copy, t.bytes, t.len);
    loaded = clean;
    if (load_into(&loaded, copy, t.len, SAVE_KEEP_IDS, &r))
        return (r.why);
    spoil_bytes(&x, copy + t.len, (uint32_t)(SAVE_ROOM - t.len));
    t.into = clean;
    (void)load_into(&t.into, copy, t.len, SAVE_KEEP_IDS, &again);
    if (memcmp(&r, &again, sizeof(r)) || memcmp(&t.into, &loaded, sizeof(loaded)))
        return ("bytes past len change the result");
    return (nullptr);
}

typedef struct {
    const char *name;
    const char *(*check)(uint64_t x, bool mutant);
    const char *mutant;
} rule_t;

static const rule_t RULES[] = {
    { "roundtrip", seed_roundtrip, "spoil" },
    { "only", seed_only, "all" },
    { "damage", seed_damage, "none" }
};
constexpr uint32_t RULE_COUNT = sizeof(RULES) / sizeof(RULES[0]);

static int run(int count, char **words)
{
    const rule_t *rule = RULES;
    bool mutant;
    int broken = 0;

    while (count > 1 && rule < RULES + RULE_COUNT
        && strcmp(rule->name, words[1]))
        rule++;
    if (count < 2 || rule == RULES + RULE_COUNT)
        return (printf("no such rule\n"), 2);
    mutant = count > 2 && !strcmp(words[2], rule->mutant);
    for (int i = 0; i < g_seeds.count; i++) {
        const char *fault = rule->check(g_seeds.seeds[i], mutant);

        if (fault) {
            printf("seed %llu: %s\n", (unsigned long long)g_seeds.seeds[i],
                fault);
            broken++;
        }
    }
    if (!broken)
        printf("rule %s: %d seeds pass\n", rule->name, g_seeds.count);
    return (broken ? 1 : 0);
}

int main(int argc, char **argv)
{
    if (argc < 2 || !read_seeds(argv[1]))
        return (printf("no seeds file\n"), 2);
    return (rows_run(run));
}
