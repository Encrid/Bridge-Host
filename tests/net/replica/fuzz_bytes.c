/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"
#include "rig.h"

static void fill_random(fuzz_t *z, size_t len, size_t header)
{
    const size_t most = len + 16 < PIPE_BYTES ? len + 16 : PIPE_BYTES;
    const size_t keep = fuzz_next(&z->x) & 1 ? header : 0;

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

void fuzz_corrupt(const rig_t *r, fuzz_t *z, const packet_t *p, bool acks)
{
    memcpy(z->bytes, p->bytes, p->len);
    z->len = p->len;
    switch (z->kind) {
        case FUZZ_RANDOM:
            fill_random(z, p->len, acks ? ACK_HEADER : STATE_HEADER);
            break;
        case FUZZ_CUT:
            z->len = (size_t)(fuzz_next(&z->x) % (p->len + !p->len));
            break;
        case FUZZ_FLIP:
            flip_bytes(z);
            break;
        default:
            fuzz_field(r, z, acks);
    }
}
