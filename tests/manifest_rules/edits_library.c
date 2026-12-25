/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "edits.h"

uint64_t edits_number(const edits_file_t *f, size_t at, int width)
{
    uint64_t n = 0;

    if (at > f->len || f->len - at < (size_t)width)
        return (0);
    for (int i = 0; i < width; i++)
        n += (uint64_t)f->bytes[at + (size_t)i] << (8 * i);
    return (n);
}

bool edits_holds(const edits_file_t *f, size_t at, const char *text,
    size_t size)
{
    return (at <= f->len && size <= f->len - at
        && !memcmp(f->bytes + at, text, size));
}

edits_place_t edits_pe(const edits_file_t *f)
{
    const size_t pe = edits_number(f, 0x3c, 4);
    const size_t table = pe + 24 + edits_number(f, pe + 20, 2);
    edits_place_t p = { "native", 0, 0 };
    size_t raw = 0;

    if (!edits_holds(f, pe, "PE\0", 4) || f->len - pe < 24)
        return (p);
    for (size_t i = table; i < table + 40 * edits_number(f, pe + 6, 2);
        i += 40) {
        if (i + 40 > f->len)
            return (p);
        if (!edits_holds(f, i, ".bridge", 8))
            continue;
        raw = edits_number(f, i + 16, 4);
        p.at = edits_number(f, i + 20, 4);
        p.size = edits_number(f, i + 8, 4);
        p.size = p.size < raw ? p.size : raw;
        return (p);
    }
    return (p);
}

edits_place_t edits_elf(const edits_file_t *f)
{
    const size_t table = edits_number(f, 0x28, 8);
    const size_t count = edits_number(f, 0x3c, 2);
    const size_t held = edits_number(f, 0x3e, 2);
    edits_place_t p = { "native", 0, 0 };
    size_t names = 0;

    if (table > f->len || (f->len - table) / 64 < count || held >= count)
        return (p);
    names = edits_number(f, table + 64 * held + 24, 8);
    for (size_t i = table; names <= f->len && i < table + 64 * count; i += 64) {
        if (!edits_holds(f, names + edits_number(f, i, 4), ".bridge", 8))
            continue;
        p.at = edits_number(f, i + 24, 8);
        p.size = edits_number(f, i + 32, 8);
        return (p);
    }
    return (p);
}
