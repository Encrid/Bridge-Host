/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "fake.h"

uint64_t fake_hash(const void *at, size_t len, uint64_t h)
{
    const uint8_t *b = at;

    for (size_t i = 0; i < len; i++)
        h = (h ^ b[i]) * 1'099'511'628'211ULL;
    return (h);
}

int fake_checksum(void *ud, uint64_t *out)
{
    const fake_t *f = ud;

    *out = fake_hash(&f->s, sizeof(f->s), 14'695'981'039'346'656'037ULL);
    return (0);
}

int64_t fake_read_tick(void *ud)
{
    const fake_t *f = ud;

    return (f->fault == 2 ? -1 : (int64_t)f->s.tick);
}
