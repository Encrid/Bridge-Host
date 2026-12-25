/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "edits.h"

static size_t find_section(const edits_file_t *f, size_t command)
{
    const size_t first = command + 72;
    const size_t last = command + edits_number(f, command + 4, 4);
    const size_t count = last < first ? 0 : edits_number(f, command + 64, 4);

    for (size_t i = first; i < first + 80 * count && i + 80 <= last
        && i + 80 <= f->len; i += 80)
        if (edits_holds(f, i, ".bridge", 8)
            && edits_holds(f, i + 16, "__TEXT", 7))
            return (i);
    return (0);
}

edits_place_t edits_macho(const edits_file_t *f)
{
    edits_place_t p = { "native", 0, 0 };
    size_t left = edits_number(f, 16, 4);
    size_t section = 0;
    size_t step = 1;

    for (size_t at = 32; left && step && !section && at < f->len; at += step) {
        if (edits_number(f, at, 4) == 0x19)
            section = find_section(f, at);
        step = edits_number(f, at + 4, 4);
        left--;
    }
    if (section)
        p = (edits_place_t){ "native", edits_number(f, section + 48, 4),
            edits_number(f, section + 40, 8) };
    return (p);
}

static bool read_leb(const edits_file_t *f, size_t *at, size_t *n)
{
    *n = 0;
    for (size_t i = 0; i < 5 && *at < f->len; i++) {
        *n += (size_t)(f->bytes[*at] % 128) << (7 * i);
        (*at)++;
        if (f->bytes[*at - 1] < 128)
            return (true);
    }
    return (false);
}

edits_place_t edits_wasm(const edits_file_t *f)
{
    const edits_place_t none = { "wasm", 0, 0 };
    edits_file_t part = *f;
    size_t size = 0;
    size_t name = 0;

    for (size_t at = 8, from = 8; at < f->len; at = part.len) {
        from = at + 1;
        if (!read_leb(f, &from, &size) || size > f->len - from)
            return (none);
        part.len = from + size;
        if (f->bytes[at] || !read_leb(&part, &from, &name) || name != 15
            || !edits_holds(&part, from, "bridge:manifest", 15))
            continue;
        return ((edits_place_t){ "wasm", from + 15, part.len - from - 15 });
    }
    return (none);
}

edits_place_t edits_find(const edits_file_t *f)
{
    edits_place_t p = {};

    if (edits_holds(f, 0, "\0asm\1\0\0", 8))
        p = edits_wasm(f);
    if (f->len > 63 && edits_holds(f, 0, "MZ", 2))
        p = edits_pe(f);
    if (f->len > 63 && edits_holds(f, 0, "\x7f" "ELF\2\1", 6))
        p = edits_elf(f);
    if (f->len > 63 && edits_holds(f, 0, "\xcf\xfa\xed\xfe", 4))
        p = edits_macho(f);
    if (p.at > f->len || p.size > f->len - p.at)
        p = (edits_place_t){ p.backend, 0, 0 };
    return (p);
}
