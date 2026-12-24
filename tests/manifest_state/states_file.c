/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static void put_size(size_t n)
{
    states_t *g = states_get();

    while (n > 127) {
        g->file[g->file_len++] = (unsigned char)(n % 128 + 128);
        n /= 128;
    }
    g->file[g->file_len++] = (unsigned char)n;
}

static void put_bytes(const void *bytes, size_t len)
{
    states_t *g = states_get();

    memcpy(g->file + g->file_len, bytes, len);
    g->file_len += len;
}

void states_make_file(void)
{
    static const char NAME[] = "bridge:manifest";
    states_t *g = states_get();
    size_t size = 0;

    for (uint32_t i = 0; i < g->word_count; i++)
        size += strlen(g->words[i]) + 1;
    g->file_len = 0;
    if (size + 64 > sizeof(g->file)) {
        states_fail("the file is too long");
        return;
    }
    put_bytes("\0asm\1\0\0", 8);
    put_size(0);
    put_size(size + sizeof(NAME));
    put_size(sizeof(NAME) - 1);
    put_bytes(NAME, sizeof(NAME) - 1);
    for (uint32_t i = 0; i < g->word_count; i++)
        put_bytes(g->words[i], strlen(g->words[i]) + 1);
}

uint32_t states_count_words(const char *key, const char **value)
{
    const states_t *g = states_get();
    const size_t len = strlen(key);
    uint32_t count = 0;

    for (uint32_t i = 0; i < g->word_count; i++) {
        if (strcspn(g->words[i], "=") != len || !g->words[i][len]
            || memcmp(g->words[i], key, len))
            continue;
        if (!count)
            *value = g->words[i] + len + 1;
        count++;
    }
    return (count);
}
