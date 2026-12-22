/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "rig.h"

static void report(const fuzz_t *z, enum fuzz_verdict verdict)
{
    static const char *const KINDS[FUZZ_KINDS] = { "random", "cut", "flip",
        "kind", "count", "index", "step" };
    static const char *const FAULTS[] = { "", "", "refused with no message",
        "changed by a refusal", "no client opened" };

    printf("fuzz: seed %u, %s: %s: ", z->seed, KINDS[z->kind],
        FAULTS[verdict]);
    for (size_t i = 0; i < z->len; i++)
        printf("%02x", z->bytes[i]);
    printf("\n");
}

static bool fuzz_seed(rig_t *r, bool acks, uint32_t seed, uint32_t *tally)
{
    const packet_t *p = acks ? &r->pipe.ack : &r->pipe.log[r->pipe.logged
        - (r->pipe.logged > 0)];
    fuzz_t z = { .x = seed * 0x9E37'79B9'7F4A'7C15ULL + 1, .seed = seed };
    enum fuzz_verdict verdict = FUZZ_TAKEN;
    bool held = true;

    for (uint32_t k = 0; k < FUZZ_KINDS; k++) {
        z.kind = (enum fuzz_kind)k;
        fuzz_corrupt(r, &z, p, acks);
        verdict = fuzz_try(r, &z, acks);
        tally[verdict < FUZZ_MUTE ? verdict : FUZZ_MUTE]++;
        if (verdict >= FUZZ_MUTE)
            report(&z, verdict);
        held = held && verdict < FUZZ_MUTE;
    }
    return (held);
}

void rig_fuzz(rig_t *r, bool acks, const char *arg)
{
    char *end = nullptr;
    uint32_t tally[3] = {};
    uint32_t held = 0;
    uint32_t seeds = 0;
    uint64_t from = 0;
    uint64_t to = 0;

    if (!*arg)
        rig_forge(r, acks);
    while (*arg >= '0' && *arg <= '9') {
        from = strtoull(arg, &end, 10);
        to = *end == '-' ? strtoull(end + 1, &end, 10) : from;
        for (uint64_t s = from; s <= to; s++, seeds++)
            held += fuzz_seed(r, acks, (uint32_t)s, tally);
        arg = end + (*end == ',');
    }
    if (*arg != '\0' || seeds)
        printf("fuzz: %u of %u seeds hold, %u taken, %u refused\n", held,
            seeds, tally[FUZZ_TAKEN], tally[FUZZ_REFUSED]);
}
