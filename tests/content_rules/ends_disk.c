/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "ends.h"
#include "os.h"

static void put_word(ends_bytes_t *b, const char *word)
{
    const size_t len = strlen(word) + 1;

    memcpy(b->bytes + b->len, word, len);
    b->len += len;
}

static ends_bytes_t make_module(uint32_t id)
{
    static const char HEAD[] = "\0asm\1\0\0\0\0\2\1z";
    ends_bytes_t b = { .len = sizeof(HEAD) + 2 };
    char identity[] = "p:a@1";

    memcpy(b.bytes, HEAD, sizeof(HEAD) - 1);
    b.bytes[11] = (char)('a' + ends_pick(26));
    b.bytes[sizeof(HEAD) + 1] = 15;
    memcpy(b.bytes + b.len, "bridge:manifest", 15);
    b.len += 15;
    identity[2] = (char)('a' + (id - 1) % ENDS_NAMES);
    identity[4] = (char)('1' + (id - 1) / ENDS_NAMES);
    put_word(&b, identity);
    put_word(&b, "abi=1");
    put_word(&b, "pinned=false");
    put_word(&b, ends_pick(4) ? "reloadable=true" : "reloadable=false");
    put_word(&b, "config=none");
    b.bytes[sizeof(HEAD)] = (char)(b.len - sizeof(HEAD) - 1);
    return (b);
}

static bool change_file(ends_file_t *f, const char *path)
{
    static const ends_bytes_t JUNK = { "junk", 4 };
    const uint32_t kind = ends_pick(8);
    const ends_file_t old = *f;

    *f = (ends_file_t){ .has = JUNK };
    f->there = kind > 1;
    f->came = ++ends_get()->now;
    if (!f->there)
        return (!os_path_entry(path) || !os_path_remove(path));
    if (kind > 2)
        f->id = 1 + ends_pick(2 * ENDS_NAMES);
    if (f->id)
        f->has = make_module(f->id);
    f->given = old.id && !memcmp(&f->has, &old.has, sizeof(old.has))
        && old.given;
    return (!os_file_write(path, f->has.bytes, f->has.len, 0));
}

bool ends_change(void)
{
    ends_t *g = ends_get();
    char path[ENDS_PATH + 16] = "";
    bool good = true;

    for (uint32_t i = 0; good && i < ENDS_FILES; i++) {
        snprintf(path, sizeof(path), "%s/%u.wasm", g->folder, i);
        if (!ends_pick(3))
            good = change_file(&g->files[i], path);
    }
    return (good);
}
