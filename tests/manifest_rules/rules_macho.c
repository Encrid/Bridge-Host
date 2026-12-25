/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_image.h"

static size_t put_commands(gen_t *g, image_t *im)
{
    const size_t before = gen_below(g, 3);
    size_t command = 32;
    size_t step = 0;

    gen_put(im->bytes, 16, before + 1, 4);
    for (size_t i = 0; i < before; i++) {
        step = 72 + 8 * gen_below(g, 4);
        gen_put(im->bytes, command, 0x18 + gen_below(g, 2), 4);
        gen_put(im->bytes, command + 4, step, 4);
        command += step;
    }
    return (command);
}

static void put_section(image_t *im, size_t at, const char *name,
    const char *segment)
{
    memcpy(im->bytes + at, name, strlen(name));
    memcpy(im->bytes + at + 16, segment, strlen(segment));
}

void make_macho(gen_t *g, image_t *im, const said_t *s)
{
    static const char *const NAMES[] = { ".bridge", ".bridges" };
    static const char *const SEGMENTS[] = { "__DATA", "__TEXT" };
    const size_t command = put_commands(g, im);
    const size_t others = gen_below(g, 3);
    const size_t section = command + 72 + 80 * others;

    im->backend = "native";
    memcpy(im->bytes, "\xcf\xfa\xed\xfe", 4);
    gen_put(im->bytes, command, 0x19, 4);
    gen_put(im->bytes, command + 4, 72 + 80 * (others + 1), 4);
    gen_put(im->bytes, command + 64, others + 1, 4);
    for (size_t i = 0; i < others; i++)
        put_section(im, command + 72 + 80 * i, NAMES[i], SEGMENTS[i]);
    put_section(im, section, ".bridge", "__TEXT");
    im->name_at = section + 6;
    im->text_at = section + 80 + gen_below(g, 8);
    gen_put(im->bytes, section + 40, s->len, 8);
    gen_put(im->bytes, section + 48, im->text_at, 4);
}
