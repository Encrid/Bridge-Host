/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bridge.h"

static uint32_t get_u32(const uint8_t *at)
{
    uint32_t value = 0;

    memcpy(&value, at, sizeof(value));
    return (value);
}

static size_t find_type(const uint8_t *bytes, size_t len, const char *name)
{
    size_t at = 32;
    uint32_t count = 0;
    const uint8_t *d = nullptr;

    for (uint32_t t = 0; t < get_u32(bytes + 16) && at + 8 <= len; t++) {
        count = get_u32(bytes + at);
        at += 4;
        d = bytes + at + 4;
        if (count && strlen(name) == get_u32(d + 8)
            && !memcmp(d + get_u32(d + 4), name, strlen(name)))
            return (at);
        for (uint32_t i = 0; i < count && at + 4 <= len; i++)
            at += 4 + get_u32(bytes + at);
    }
    return (0);
}

static void rehash(uint8_t *bytes, size_t len)
{
    uint64_t hash = 14'695'981'039'346'656'037u;
    uint64_t stated = len;

    memcpy(bytes + 24, &stated, sizeof(stated));
    for (size_t i = 0; i + 8 < len; i++)
        hash = (hash ^ bytes[i]) * 1'099'511'628'211u;
    memcpy(bytes + len - 8, &hash, sizeof(hash));
}

void bridge_save_forge(bridge_save_t *b)
{
    const char *word = b->loss_count ? b->losses[0] : "";
    char name[BRIDGE_SAVE_PATH] = "";
    uint32_t size = 0;
    size_t at = 0;

    if (strncmp(word, "forge=", 6) || sscanf(word + 6, "%511[^=]=%u", name,
        &size) != 2)
        return;
    at = find_type(b->bytes, b->len, name);
    if (!at)
        return;
    b->losses++;
    b->loss_count--;
    memcpy(b->bytes + at + 4, &size, sizeof(size));
    rehash(b->bytes, b->len);
    printf("forged: %s with a struct_size of %u\n", name, size);
}
