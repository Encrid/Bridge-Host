/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edits.h"

edits_fields_t *edits_fields(void)
{
    static edits_fields_t all;

    return (&all);
}

static uint64_t draw_number(gen_t *g, const image_t *im, uint64_t was)
{
    const uint64_t to[] = { 0, 1, 2, was + 1, was - 1, im->len, im->len + 1,
        im->len - 1, im->text_at, UINT32_MAX, UINT64_MAX,
        gen_below(g, im->len + 1), was + gen_below(g, 90),
        im->len - im->text_len + 1 };

    return (to[gen_below(g, 14)]);
}

static void change_field(gen_t *g, image_t *im)
{
    const edits_fields_t *all = edits_fields();
    const edits_field_t *f = &all->all[gen_below(g, all->count + !all->count)];
    uint64_t was = 0;

    if (!all->count)
        return;
    for (int i = f->width; i > 0; i--)
        was = was << 8 | im->bytes[f->at + (size_t)i - 1];
    gen_put(im->bytes, f->at, draw_number(g, im, was), f->width);
}

static void change_byte(gen_t *g, image_t *im, size_t from, size_t to)
{
    static const unsigned char TO[] = { 0, 1, '=', '@', ':', 0x80, 0xff, 'x' };
    unsigned char *byte = im->bytes + from + gen_below(g, to - from);

    if (gen_below(g, 2))
        *byte = TO[gen_below(g, 8)];
    else
        *byte ^= (unsigned char)(1U << gen_below(g, 8));
}

void edits_change(gen_t *g, image_t *im)
{
    const uint64_t shape = gen_below(g, 8);

    if (shape == 1 || shape == 2)
        change_field(g, im);
    if (shape == 2 && gen_below(g, 2))
        change_field(g, im);
    if (shape == 3)
        change_byte(g, im, 0, im->text_at);
    if (shape == 4 && im->text_len)
        change_byte(g, im, im->text_at, im->len);
    if (shape == 5 && gen_below(g, 2))
        im->len = gen_below(g, im->len);
    else if (shape == 5)
        im->len += gen_below(g, 90);
}
