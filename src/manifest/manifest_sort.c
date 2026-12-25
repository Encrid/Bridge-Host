/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "manifest_inside.h"

static uint32_t get_end(uint32_t at, uint32_t width, uint32_t count)
{
    return (width < count - at ? at + width : count);
}

static void merge(const char *const *texts, const uint32_t *from,
    uint32_t *into, const uint32_t ends[3])
{
    uint32_t left = ends[0];
    uint32_t right = ends[1];
    bool first = false;

    for (uint32_t i = ends[0]; i < ends[2]; i++) {
        first = left < ends[1] && (right == ends[2]
            || strcmp(texts[from[left]], texts[from[right]]) <= 0);
        into[i] = first ? from[left++] : from[right++];
    }
}

static void merge_all(const char *const *texts, const uint32_t *from,
    uint32_t *into, const uint32_t sizes[2])
{
    uint32_t ends[3] = {};

    for (uint32_t at = 0; at < sizes[0]; at = ends[2]) {
        ends[0] = at;
        ends[1] = get_end(at, sizes[1], sizes[0]);
        ends[2] = get_end(ends[1], sizes[1], sizes[0]);
        merge(texts, from, into, ends);
    }
}

uint32_t *manifest_sort(const char *const *texts, uint32_t count)
{
    uint32_t *order = malloc(sizeof(*order) * 2 * count);
    uint32_t *from = order;
    uint32_t *into = order ? order + count : nullptr;
    uint32_t *was = nullptr;

    for (uint32_t i = 0; order && i < count; i++)
        order[i] = i;
    for (uint32_t width = 1; order && width < count; width *= 2) {
        merge_all(texts, from, into, (const uint32_t[2]){ count, width });
        was = from;
        from = into;
        into = was;
    }
    if (from != order)
        memcpy(order, from, sizeof(*order) * count);
    return (order);
}
