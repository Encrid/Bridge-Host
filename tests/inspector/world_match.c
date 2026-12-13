/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "world_fake.h"

int fake_match(void *ud, const bridge_match_t *query, uint64_t *out,
    int max)
{
    static const uint64_t IDS[] = { 5, 7, 8, 9, 12, 20, 21, 22, 23 };
    int fault = *(int *)ud;
    int count = fault == FAKE_MATCH_MANY ? 9 : 3;

    printf("match:");
    for (uint32_t i = 0; i < query->count; i++)
        printf(" %u/%u/%u", query->terms[i].type, query->terms[i].access,
            query->terms[i].oper);
    printf("\n");
    if (fault == FAKE_MATCH)
        return (-1);
    memcpy(out, IDS, (size_t)(count < max ? count : max) * sizeof(*out));
    return (count);
}
