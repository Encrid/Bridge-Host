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
    size_t pe = 0x40 + 8 * gen_below(g, 4);
    size_t optional = 8 * gen_below(g, 3);
    size_t before = gen_below(g, 3);
    size_t table = pe + 24 + optional;
    size_t bridge = table + 40 * before;
    size_t at = bridge + 40 + 8 * gen_below(g, 3);

    im->backend = "native";
    memcpy(im->bytes, "MZ", 2);
    gen_put(im->bytes, 0x3c, pe, 4);
    memcpy(im->bytes + pe, "PE\0\0", 4);
    gen_put(im->bytes, pe + 6, before + 1, 2);
    gen_put(im->bytes, pe + 20, optional, 2);
    for (size_t i = 0; i < before; i++)
        memcpy(im->bytes + table + 40 * i, ".text\0\0\0", 8);
    memcpy(im->bytes + bridge, ".bridge\0", 8);
    im->name_at = bridge + 6;
    pe_sizes(g, im, bridge, s);
    gen_put(im->bytes, bridge + 20, at, 4);
    im->text_at = at;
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

void make_macho(gen_t *g, image_t *im, const said_t *s)
{
    size_t before = gen_below(g, 3);
    size_t command = 32;

    im->backend = "native";
    memcpy(im->bytes, "\xcf\xfa\xed\xfe", 4);
    gen_put(im->bytes, 16, before + 1, 4);
    for (size_t i = 0; i < before; i++) {
        gen_put(im->bytes, command, 1, 4);
        gen_put(im->bytes, command + 4, 8 + 8 * gen_below(g, 4), 4);
        command += im->bytes[command + 4];
    }
    gen_put(im->bytes, command, 0x19, 4);
    gen_put(im->bytes, command + 4, 72 + 80, 4);
    gen_put(im->bytes, command + 64, 1, 4);
    memcpy(im->bytes + command + 72, ".bridge\0", 8);
    memcpy(im->bytes + command + 72 + 16, "__TEXT\0", 7);
    im->name_at = command + 72 + 6;
    im->text_at = command + 72 + 80 + gen_below(g, 8);
    gen_put(im->bytes, command + 72 + 40, s->len, 8);
    gen_put(im->bytes, command + 72 + 48, im->text_at, 4);
}
