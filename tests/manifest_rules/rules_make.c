/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_image.h"

static void pe_sizes(gen_t *g, image_t *im, size_t bridge, const said_t *s)
{
    size_t more = 0;

    if (gen_below(g, 2))
        more = gen_below(g, 64);
    gen_put(im->bytes, bridge + 8, s->len + more, 4);
    gen_put(im->bytes, bridge + 16, s->len, 4);
    if (gen_below(g, 2)) {
        gen_put(im->bytes, bridge + 8, s->len, 4);
        gen_put(im->bytes, bridge + 16, s->len + gen_below(g, 64), 4);
    }
}

void make_pe(gen_t *g, image_t *im, const said_t *s)
{
    static const char OTHERS[][9] = { ".text\0\0", ".bridges" };
    size_t pe = 0x40 + 8 * gen_below(g, 4);
    size_t optional = 8 * gen_below(g, 3);
    size_t before = gen_below(g, 3);
    size_t table = pe + 24 + optional;
    size_t bridge = table + 40 * before;

    im->backend = "native";
    memcpy(im->bytes, "MZ", 2);
    gen_put(im->bytes, 0x3c, pe, 4);
    memcpy(im->bytes + pe, "PE\0\0", 4);
    gen_put(im->bytes, pe + 6, before + 1, 2);
    gen_put(im->bytes, pe + 20, optional, 2);
    for (size_t i = 0; i < before; i++)
        memcpy(im->bytes + table + 40 * i, OTHERS[gen_below(g, 2)], 8);
    memcpy(im->bytes + bridge, ".bridge\0", 8);
    im->name_at = bridge + 6;
    pe_sizes(g, im, bridge, s);
    im->text_at = bridge + 40 + 8 * gen_below(g, 3);
    gen_put(im->bytes, bridge + 20, im->text_at, 4);
}

void make_elf(gen_t *g, image_t *im, const said_t *s)
{
    static const char names[] = "\0.text\0.bridge";
    size_t before = gen_below(g, 3);
    size_t count = before + 3;
    size_t table = 0x40 + sizeof(names) + gen_below(g, 8);
    size_t bridge = table + 64 * (count - 1);

    im->backend = "native";
    memcpy(im->bytes, "\x7f" "ELF\x02\x01", 6);
    gen_put(im->bytes, 0x28, table, 8);
    gen_put(im->bytes, 0x3c, count, 2);
    gen_put(im->bytes, 0x3e, 1, 2);
    memcpy(im->bytes + 0x40, names, sizeof(names));
    gen_put(im->bytes, table + 64 + 24, 0x40, 8);
    for (size_t i = 0; i < before; i++)
        gen_put(im->bytes, table + 64 * (2 + i), 1, 4);
    gen_put(im->bytes, bridge, 7, 4);
    im->name_at = 0x40 + 7 + 6;
    im->text_at = bridge + 64 + gen_below(g, 8);
    gen_put(im->bytes, bridge + 24, im->text_at, 8);
    gen_put(im->bytes, bridge + 32, s->len, 8);
}
