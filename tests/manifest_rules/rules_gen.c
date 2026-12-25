/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edits.h"

uint64_t gen_next(gen_t *g)
{
    g->state ^= g->state << 13;
    g->state ^= g->state >> 7;
    g->state ^= g->state << 17;
    return (g->state);
}

uint64_t gen_below(gen_t *g, uint64_t n)
{
    return (gen_next(g) % n);
}

void gen_put(unsigned char *b, size_t at, uint64_t n, int width)
{
    edits_fields_t *all = edits_fields();

    if (all->count < EDITS_FIELDS)
        all->all[all->count++] = (edits_field_t){ at, width };
    for (int i = 0; i < width; i++)
        b[at + (size_t)i] = (unsigned char)(n >> (8 * i));
}

void gen_letters(gen_t *g, char *out, size_t n)
{
    for (size_t i = 0; i < n; i++)
        out[i] = (char)('a' + gen_below(g, 26));
    out[n] = '\0';
}

void gen_fill(gen_t *g, unsigned char *b, size_t n)
{
    for (size_t i = 0; i < n; i++)
        b[i] = (unsigned char)gen_next(g);
}
