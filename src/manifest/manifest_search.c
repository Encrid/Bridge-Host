/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "manifest_inside.h"

static int compare(const char *word, const char *key, size_t len)
{
    const int less = strncmp(word, key, len);

    return (less ? less : (unsigned char)word[len] - '=');
}

static uint32_t find_first(const manifest_made_t *made, const char *key,
    size_t len)
{
    uint32_t low = 0;
    uint32_t high = made->word_count;
    uint32_t at = 0;

    while (low < high) {
        at = low + (high - low) / 2;
        if (compare(made->words[made->order[at]], key, len) < 0)
            low = at + 1;
        else
            high = at;
    }
    return (low);
}

uint32_t manifest_search(const manifest_module_t *m, const char *key,
    const char **value)
{
    const manifest_made_t *made = m->made;
    const size_t len = strlen(key);
    const uint32_t first = find_first(made, key, len);
    uint32_t count = 0;

    while (count < 2 && first + count < made->word_count
        && !compare(made->words[made->order[first + count]], key, len))
        count++;
    if (count)
        *value = made->words[made->order[first]] + len + 1;
    return (count);
}
