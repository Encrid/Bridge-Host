/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static const forge_t FORGES[] = {
    { "damage", 0, 45, 7, false, 0, 0 }, { "short", 0, 0, 'B', false, -1, 0 },
    { "magic", 0, 0, 'X', true, 0, 0 }, { "version", 0, 8, 3, true, 0, 0 },
    { "stated", 0, 25, 0xFF, true, 0, 0 }, { "types", 0, 17, 0x10, true, 0, 0 },
    { "order", 1, 0, 10, true, 0, 0 }, { "place", 2, 4, 99, true, 0, 0 },
    { "rows", 2, 1, 0x10, true, 0, 0 }, { "tail", 0, 0, 'B', true, 1, 0 },
    { "entities", 0, 21, 0x10, true, 0, 0 },
    { "zero", 1, 0, 0, true, 0, 0 }, { "cut", 0, 0, 'B', true, -14, 0 },
    { "two", 0, 8, 2, true, 0, 0 }, { "on", 2, 8, 2, true, 0, 0 },
    { "desc", 0, 84, 2, true, 0, 0 }, { "count", 0, 32, 0, true, 0, 0 },
    { "set", 0, 39, 0x7F, true, 0, 0 }, { "many", 0, 33, 0x10, true, 0, 0 },
    { "listcount", 2, 51, 0x7F, true, 0, 0 }, { "lit", 2, 8, 1, true, 0, 0 },
    { "flag", 2, 107, 7, true, 0, 0 }, { "turn", 0, 0, 0, true, 0, 0 }
};
constexpr uint32_t FORGE_COUNT = sizeof(FORGES) / sizeof(FORGES[0]);

static size_t find_base(const uint8_t *bytes, size_t len, uint32_t base)
{
    static const uint64_t IDS[3] = { 5, 9, 12 };

    for (size_t at = 0; base && at + sizeof(IDS) <= len; at++)
        if (!memcmp(bytes + at, IDS, sizeof(IDS)))
            return (at + (base == 2 ? sizeof(IDS) : 0));
    return (0);
}

static void rehash(uint8_t *bytes, size_t len)
{
    uint64_t hash = 14'695'981'039'346'656'037u;
    uint64_t stated = len;

    if (bytes[25] != 0xFF)
        memcpy(bytes + 24, &stated, sizeof(stated));
    for (size_t i = 0; i + 8 < len; i++)
        hash = (hash ^ bytes[i]) * 1'099'511'628'211u;
    memcpy(bytes + len - 8, &hash, sizeof(hash));
}

static void turn_three(uint8_t *bytes, const size_t *ends)
{
    uint8_t copy[SAVE_ROOM];
    size_t at = 0;

    for (int k = 2; k >= 0; k--) {
        memcpy(copy + at, bytes + ends[k], ends[k + 1] - ends[k]);
        at += ends[k + 1] - ends[k];
    }
    memcpy(bytes + ends[0], copy, at);
}

static void turn(uint8_t *bytes, size_t len)
{
    static const uint32_t COLUMNS[3] = { 24, 55, 12 };
    size_t types[4] = {};
    size_t columns[4] = { 0, 0, 0, len - 8 };
    size_t at = 32;
    uint32_t count = 0;
    uint32_t size = 0;

    for (uint32_t t = 0; t < 5; t++) {
        types[t < 2 ? 0 : t - 2] = at;
        memcpy(&count, bytes + at, sizeof(count));
        at += sizeof(count);
        for (uint32_t i = 0; i < count; i++, at += sizeof(size) + size)
            memcpy(&size, bytes + at, sizeof(size));
    }
    types[3] = at;
    for (int k = 2; k >= 0; k--)
        columns[k] = columns[k + 1] - COLUMNS[k];
    turn_three(bytes, types);
    turn_three(bytes, columns);
}

bool forge(const char *name, uint8_t *bytes, size_t *len)
{
    const forge_t *f = FORGES;

    while (f < FORGES + FORGE_COUNT && strcmp(f->name, name))
        f++;
    if (f == FORGES + FORGE_COUNT)
        return (false);
    if (!strcmp(name, "turn"))
        turn(bytes, *len);
    else
        bytes[find_base(bytes, *len, f->base) + f->at] = f->value;
    if (f->grow < 0)
        *len = f->grow == -1 ? 20 : *len - (size_t)-f->grow;
    if (f->grow > 0)
        memmove(bytes + *len - 7, bytes + *len - 8, 8);
    *len += f->grow > 0;
    if (f->rehash)
        rehash(bytes, *len);
    return (true);
}
