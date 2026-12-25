/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "many.h"

uint32_t many_pick(uint32_t below)
{
    many_t *g = many_get();

    g->x ^= g->x << 13;
    g->x ^= g->x >> 7;
    g->x ^= g->x << 17;
    return ((uint32_t)((g->x >> 16) % below));
}

void many_get_name(char *name, uint32_t at)
{
    const many_t *g = many_get();

    snprintf(name, MANY_WORD, "%.*s%s%x", (int)g->prefix,
        "nnnnnnnnnnnnnnnn", g->equal ? "=" : "", at * 40'503U % MANY_NAMES);
}
