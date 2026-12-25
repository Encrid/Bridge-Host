/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "manifest_inside.h"

static uint32_t split_words(const manifest_t *who, const char **words)
{
    const char *text = who->identity;
    uint32_t count = 0;

    for (size_t at = 0; at < who->size; at += strlen(text + at) + 1) {
        if (words)
            words[count] = text + at;
        count++;
    }
    return (count);
}

static bool keep_words(const manifest_module_t *m)
{
    manifest_made_t *made = m->made;
    const uint32_t count = split_words(m->who, nullptr);
    const char **words = manifest_keep(made,
        malloc(sizeof(*words) * count));

    if (!words)
        return (false);
    split_words(m->who, words);
    made->words = words;
    made->word_count = count;
    made->words_of = m->who->identity;
    made->order = nullptr;
    return (true);
}

bool manifest_split(const manifest_module_t *m)
{
    manifest_made_t *made = m->made;

    if (made->words_of != m->who->identity && !keep_words(m))
        return (false);
    if (!made->order)
        made->order = manifest_keep(made,
            manifest_sort(made->words, made->word_count));
    return (made->order != nullptr);
}
