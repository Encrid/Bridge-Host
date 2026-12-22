/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

uint64_t fuzz_next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

static void fill_random(fuzz_t *z, size_t len, bool sealed)
{
    const size_t most = len + 64 < SAVE_ROOM ? len + 64 : SAVE_ROOM;
    const size_t keep = sealed ? FUZZ_HEAD : 0;

    z->len = (size_t)(fuzz_next(&z->x) % (most + 1));
    for (size_t i = keep < len ? keep : len; i < z->len; i++)
        z->bytes[i] = (uint8_t)fuzz_next(&z->x);
}

static void flip_bytes(fuzz_t *z)
{
    const uint64_t flips = 1 + fuzz_next(&z->x) % 4;
    size_t at = 0;

    for (uint64_t i = 0; i < flips && z->len; i++) {
        at = (size_t)(fuzz_next(&z->x) % z->len);
        z->bytes[at] ^= (uint8_t)(1 + fuzz_next(&z->x) % 255);
    }
}

void fuzz_corrupt(fuzz_t *z, const uint8_t *clean, size_t len)
{
    const bool sealed = fuzz_next(&z->x) & 1;

    memcpy(z->bytes, clean, len);
    z->len = len;
    switch (z->kind) {
        case FUZZ_RANDOM:
            fill_random(z, len, sealed);
            break;
        case FUZZ_CUT:
            z->len = (size_t)(fuzz_next(&z->x) % (len + !len));
            break;
        case FUZZ_FLIP:
            flip_bytes(z);
            break;
        default:
            fuzz_set_sizes(z);
    }
    if (sealed || z->kind == FUZZ_SIZES)
        fuzz_seal(z, z->kind == FUZZ_RANDOM || z->kind == FUZZ_CUT);
}
