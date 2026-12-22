/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "rig.h"

bool rig_spawns(rig_t *r, uint32_t first, const char *count)
{
    char word[48];
    const unsigned long n = strtoul(count, nullptr, 10);

    if (n > FAKE_MOST) {
        printf("spawns: %lu entities are past the most, %u\n", n, FAKE_MOST);
        return (true);
    }
    for (unsigned long i = 0; i < n; i++) {
        snprintf(word, sizeof(word), "spawn:%lu:5", first + i);
        (void)rig_op(r, word);
    }
    return (true);
}
