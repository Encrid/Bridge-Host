/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "world.h"

void fuzz_seal(fuzz_t *z, bool stated)
{
    uint64_t hash = 14'695'981'039'346'656'037u;
    const uint64_t len = z->len;

    if (z->len < sizeof(hash))
        return;
    if (stated && z->len >= FUZZ_HEAD)
        memcpy(z->bytes + 24, &len, sizeof(len));
    for (size_t i = 0; i + sizeof(hash) < z->len; i++)
        hash = (hash ^ z->bytes[i]) * 1'099'511'628'211u;
    memcpy(z->bytes + z->len - sizeof(hash), &hash, sizeof(hash));
}

void fuzz_set_sizes(fuzz_t *z)
{
    static const size_t AT[6] = { 12, 16, 20, 24, 32, 36 };
    const size_t at = AT[fuzz_next(&z->x) % 6];
    const size_t width = at == 24 ? 8 : 4;
    uint64_t was = 0;
    uint64_t value = fuzz_next(&z->x);
    const uint64_t pick = value % 8;

    memcpy(&was, z->bytes + at, width);
    if (pick < 7)
        value = (const uint64_t[7]){ 0, 1, was - 1, was + 1, UINT32_MAX,
            INT32_MAX, z->len }[pick];
    memcpy(z->bytes + at, &value, width);
}

void fuzz_report(const fuzz_t *z, enum fuzz_verdict verdict)
{
    static const char *const KINDS[FUZZ_KINDS] = { "random", "cut", "flip",
        "sizes" };
    static const char *const FAULTS[] = { "", "", "refused with no message",
        "changed by a refusal" };

    printf("fuzz: seed %u, %s: %s: %s: ", z->seed, KINDS[z->kind],
        FAULTS[verdict], z->why);
    for (size_t i = 0; i < z->len; i++)
        printf("%02x", z->bytes[i]);
    printf("\n");
}
