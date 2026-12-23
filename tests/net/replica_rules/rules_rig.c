/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "rules.h"

uint64_t next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

uint32_t pick(uint64_t *x, uint32_t n)
{
    return ((uint32_t)(next(x) % n));
}

rig_t *open_rig(const char *const *words, uint32_t count)
{
    rig_t *r = calloc(1, sizeof(*r));

    if (!r)
        return (nullptr);
    rig_defaults(r);
    for (uint32_t i = 0; i < count; i++)
        (void)rig_set(r, words[i]);
    if (rig_open(r))
        return (r);
    rig_close(r);
    free(r);
    return (nullptr);
}

void close_rig(rig_t *r)
{
    rig_close(r);
    free(r);
}

void say(rig_t *r, const char *fmt, uint32_t a, int b)
{
    char word[64];

    (void)snprintf(word, sizeof(word), fmt, a, b);
    (void)rig_op(r, word);
}
