/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "states.h"

states_t *states_get(void)
{
    static states_t all;

    return (&all);
}

uint32_t states_pick(uint32_t below)
{
    uint64_t *x = &states_get()->x;

    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return ((uint32_t)((*x >> 11) % below));
}

int64_t states_whole(void)
{
    static const int64_t EDGES[] = { INT64_MIN, -1, 0, 1, 2, 7, 8, 255, 256,
        UINT32_MAX, (int64_t)UINT32_MAX + 1, INT64_MAX };

    if (states_pick(2))
        return (EDGES[states_pick(12)]);
    return (states_pick(300));
}

const char *states_text(void)
{
    static const char *const TEXTS[] = { "", "none", "fail", "skip", "one",
        "two", "non", "one two", "fail skip", " ", "none ", "wo", "ab", "x",
        "true", "7" };

    return (TEXTS[states_pick(16)]);
}

void states_fail(const char *why)
{
    states_t *g = states_get();

    if (!g->failed)
        printf("the seed: %s\n", why);
    g->failed = true;
}
