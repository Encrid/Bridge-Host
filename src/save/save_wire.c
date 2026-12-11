/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

void save_put(save_out_t *out, const void *bytes, size_t len)
{
    if (out->bytes && len)
        memcpy(out->bytes + out->at, bytes, len);
    out->at += len;
}

void save_put_u32(save_out_t *out, uint32_t value)
{
    save_put(out, &value, sizeof(value));
}

uint64_t save_hash(const uint8_t *bytes, size_t len)
{
    uint64_t hash = 14'695'981'039'346'656'037u;

    for (size_t i = 0; i < len; i++)
        hash = (hash ^ bytes[i]) * 1'099'511'628'211u;
    return (hash);
}
