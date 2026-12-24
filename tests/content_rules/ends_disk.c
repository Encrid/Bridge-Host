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
    ends_bytes_t b = { .len = sizeof(HEAD) + 2, .id = id,
        .hot = ends_pick(4) };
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
    put_word(&b, b.hot ? "reloadable=true" : "reloadable=false");
    put_word(&b, "config=none");
    b.bytes[sizeof(HEAD)] = (char)(b.len - sizeof(HEAD) - 1);
    return (b);
}

static ends_bytes_t draw_bytes(const ends_file_t *f)
{
    static const ends_bytes_t JUNK = { .bytes = "junk", .len = 4 };
    uint32_t id = f->has.id;

    if (!f->there && f->was.id && ends_pick(6))
        return (f->was);
    if (!ends_pick(6))
        return (JUNK);
    if (!id || !ends_pick(4))
        id = 1 + ends_pick(2 * ENDS_NAMES);
    else
        id = (id + ENDS_NAMES - 1) % (2 * ENDS_NAMES) + 1;
    return (make_module(id));
}

static bool change_file(uint32_t at, const char *path)
{
    ends_file_t *f = &ends_get()->files[at];
    const ends_bytes_t old = f->has;
    const bool held = ends_is_held(at);
    const bool goes = !ends_pick(held ? 2 : 4);

    f->held = held ? old : f->held;
    f->came = ++ends_get()->now;
    if (goes) {
        f->was = f->there ? old : f->was;
        f->has = (ends_bytes_t){};
        f->there = false;
        f->given = false;
        return (!os_path_entry(path) || !os_path_remove(path));
    }
    f->has = draw_bytes(f);
    f->given = f->given && !memcmp(&f->has, &old, sizeof(old));
    f->there = true;
    return (!os_file_write(path, f->has.bytes, f->has.len, 0));
}

bool ends_change(void)
{
    ends_t *g = ends_get();
    char path[ENDS_PATH + 16] = "";
    bool good = true;

    for (uint32_t i = 0; good && i < ENDS_FILES; i++) {
        snprintf(path, sizeof(path), "%s/%u.wasm", g->folder, i);
        if (ends_pick(3) < 1U + ends_is_kept(i))
            good = change_file(i, path);
    }
    return (good);
}
