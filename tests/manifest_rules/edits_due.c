/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "edits.h"

static const char *get_end(const edits_due_t *due)
{
    if (!due->m.identity[0])
        return ("its manifest is empty");
    return (due->m.abi ? "" : "states no abi");
}

static void read_all(const char *text, size_t size, edits_due_t *due)
{
    size_t at = 0;
    size_t len = 0;

    for (; !due->why[0] && at < size && text[at]; at += len + 1) {
        len = strnlen(text + at, size - at);
        if (len == size - at)
            strcpy(due->why, "its manifest has a word with no zero byte at its "
                "end");
        else if (at + len + 1 > WORDS_MOST)
            strcpy(due->why, "its manifest has more than 65536 bytes");
        else
            (at ? edits_word : edits_first)(due, text + at);
    }
    due->m.size = at;
    if (!due->why[0])
        strcpy(due->why, get_end(due));
}

void edits_words(const edits_file_t *f, edits_due_t *due)
{
    const edits_place_t p = edits_find(f);

    *due = (edits_due_t){ .m.identity = "" };
    due->m.config = "";
    due->m.settings = "";
    due->m.backend = p.backend;
    if (!p.backend)
        strcpy(due->why, "neither a wasm module nor a library");
    else if (!p.size)
        strcpy(due->why, "no manifest");
    else
        read_all((const char *)f->bytes + p.at, p.size, due);
}

uint32_t edits_count(const edits_file_t *f, const char *key, size_t *at)
{
    const edits_place_t p = edits_find(f);
    const char *text = (const char *)f->bytes + p.at;
    const size_t name = strlen(key);
    uint32_t count = 0;
    size_t len = 0;

    for (size_t i = 0; i < p.size && text[i]; i += len + 1) {
        len = strnlen(text + i, p.size - i);
        if (len <= name || memcmp(text + i, key, name)
            || text[i + name] != '=')
            continue;
        *at = count ? *at : p.at + i + name + 1;
        count++;
    }
    return (count);
}
