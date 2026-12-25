/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reads.h"
#include "world.h"

static enum fuzz_verdict try_load(test_t *t, fuzz_t *z, const char *mode)
{
    static world_t was;
    save_target_t target = {};
    save_result_t r = {};

    memset(&t->into, 0, sizeof(t->into));
    (void)world_shape(&t->into, "lists");
    world_fill(&t->into);
    t->into.quiet = true;
    memcpy(&was, &t->into, sizeof(was));
    target = world_get_target(&t->into);
    t->c = (save_load_config_t){ z->bytes, z->len, nullptr, 0, SAVE_NEW_IDS };
    if (!fuzz_load(&target, &t->c, &r, !strcmp(mode, "past")))
        return (FUZZ_LOADED);
    memcpy(z->why, r.why, sizeof(z->why));
    z->why[0] = strcmp(mode, "mute") ? z->why[0] : '\0';
    t->into.arena_used += !strcmp(mode, "spoil");
    if (!z->why[0])
        return (FUZZ_MUTE);
    return (memcmp(&was, &t->into, sizeof(was)) ? FUZZ_CHANGED
        : FUZZ_REFUSED);
}

static bool fuzz_seed(test_t *t, uint32_t seed, const char *mode,
    uint32_t *tally)
{
    static fuzz_t z;
    enum fuzz_verdict verdict = FUZZ_LOADED;
    bool held = true;

    z = (fuzz_t){ .x = seed * 0x9E37'79B9'7F4A'7C15ULL + 1, .seed = seed };
    for (uint32_t k = 0; k < FUZZ_KINDS; k++) {
        z.kind = (enum fuzz_kind)k;
        fuzz_corrupt(&z, t->bytes, t->len);
        verdict = try_load(t, &z, mode);
        tally[verdict < FUZZ_MUTE ? verdict : FUZZ_MUTE]++;
        if (verdict >= FUZZ_MUTE)
            fuzz_report(&z, verdict);
        held = held && verdict < FUZZ_MUTE;
    }
    return (held);
}

static void run_seeds(test_t *t, const char *arg, const char *mode)
{
    char *end = nullptr;
    uint32_t tally[3] = {};
    uint32_t held = 0;
    uint32_t seeds = 0;
    uint64_t from = 0;
    uint64_t to = 0;

    while (*arg >= '0' && *arg <= '9') {
        from = strtoull(arg, &end, 10);
        to = *end == '-' ? strtoull(end + 1, &end, 10) : from;
        for (uint64_t s = from; s <= to; s++, seeds++)
            held += fuzz_seed(t, (uint32_t)s, mode, tally);
        arg = end + (*end == ',');
    }
    printf("fuzz: %u of %u seeds hold, %u loaded, %u refused\n", held,
        seeds, tally[FUZZ_LOADED], tally[FUZZ_REFUSED]);
}

static int fuzz_run(const char *seeds, const char *mode)
{
    static test_t t;
    static fuzz_t clean;
    save_source_t s = {};

    memset(&t, 0, sizeof(t));
    if (!world_shape(&t.from, "lists"))
        return (2);
    world_fill(&t.from);
    s = world_get_source(&t.from);
    t.len = save_write(&s, t.bytes, SAVE_ROOM);
    memcpy(clean.bytes, t.bytes, t.len);
    clean.len = t.len;
    printf("fuzz: the clean save of %zu bytes %s\n", t.len,
        try_load(&t, &clean, "-") == FUZZ_LOADED ? "loads" : "is refused");
    run_seeds(&t, seeds, mode);
    return (0);
}

int save_run_other(int count, char **words)
{
    if (count == 4 && !strcmp(words[1], "fuzz"))
        return (fuzz_run(words[2], words[3]));
    return (reads_run(count, words));
}
