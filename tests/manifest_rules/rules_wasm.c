/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_image.h"

static const make_fn_t MAKE[4] = { make_pe, make_elf, make_macho,
    nullptr };

static size_t leb(unsigned char *b, size_t at, size_t n)
{
    do {
        b[at++] = (unsigned char)((n & 0x7f) | (n > 0x7f ? 0x80 : 0));
        n >>= 7;
    } while (n);
    return (at);
}

static void make_wasm(gen_t *g, image_t *im, const said_t *s)
{
    size_t at = 8;
    size_t size = 0;

    im->backend = "wasm";
    memcpy(im->bytes, "\0asm\1\0\0\0", 8);
    for (uint64_t i = gen_below(g, 3); i > 0; i--) {
        size = gen_below(g, 200);
        im->bytes[at++] = (unsigned char)(1 + gen_below(g, 11));
        at = leb(im->bytes, at, size);
        gen_fill(g, im->bytes + at, size);
        at += size;
    }
    im->bytes[at++] = 0;
    at = leb(im->bytes, at, 16 + s->len);
    at = leb(im->bytes, at, 15);
    memcpy(im->bytes + at, "bridge:manifest", 15);
    im->name_at = at + 14;
    im->text_at = at + 15;
}

void make(gen_t *g, image_t *im, const said_t *s)
{
    uint64_t kind = 0;

    memset(im, 0, sizeof(*im));
    kind = gen_below(g, 4);
    if (g->index < FORMATS)
        kind = (uint64_t)g->index;
    im->kind = kind;
    if (MAKE[kind])
        MAKE[kind](g, im, s);
    else
        make_wasm(g, im, s);
    memcpy(im->bytes + im->text_at, s->text, s->len);
    im->text_len = s->len;
    im->len = im->text_at + s->len;
}
