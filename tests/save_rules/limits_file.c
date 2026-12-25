/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "save.h"

size_t limit_find_set(const uint8_t *bytes, uint32_t type)
{
    size_t at = SAVE_HEAD;
    uint32_t count = 0;
    uint32_t len = 0;

    for (uint32_t t = 0; t < type; t++) {
        memcpy(&count, bytes + at, sizeof(count));
        at += sizeof(count);
        for (uint32_t i = 0; i < count; i++, at += sizeof(len) + len)
            memcpy(&len, bytes + at, sizeof(len));
    }
    return (at);
}

void limit_seal(uint8_t *bytes, size_t len)
{
    const uint64_t stated = len;
    uint64_t hash = 0;

    memcpy(bytes + SAVE_HEAD - sizeof(stated), &stated, sizeof(stated));
    hash = save_hash(bytes, len - SAVE_HASH);
    memcpy(bytes + len - SAVE_HASH, &hash, sizeof(hash));
}

bool limit_loads(const uint8_t *bytes, size_t len)
{
    const save_target_t t = limit_get_target();
    const save_load_config_t c = { bytes, len, nullptr, 0, SAVE_NEW_IDS };
    save_result_t r = {};

    return (!save_load(&t, &c, &r));
}

bool limit_opens(void)
{
    const save_reads_t r = limit_get_reads();
    char why[SAVE_WHY_MOST] = "";
    save_world_t *w = save_world_open(&r, why);
    const bool opens = w != nullptr;

    save_world_close(w);
    return (opens && !why[0]);
}
