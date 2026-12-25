/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "manifest_inside.h"

void manifest_add_name(manifest_names_t *into, const char *name)
{
    const char **more = nullptr;

    for (uint32_t i = 0; i < into->count; i++)
        if (!strcmp(into->names[i], name))
            return;
    more = realloc(into->names, sizeof(*more) * (into->count + 1));
    into->lost = into->lost || !more;
    if (!more)
        return;
    into->names = more;
    into->names[into->count++] = name;
}

static void drop_again(const char **names, const uint32_t *order,
    uint32_t count)
{
    uint32_t first = 0;

    for (uint32_t i = 1; i < count; i++) {
        if (strcmp(names[order[first]], names[order[i]]))
            first = i;
        else
            names[order[i]] = nullptr;
    }
}

void manifest_drop_repeats(manifest_names_t *names)
{
    uint32_t *order = names->count > 1
        ? manifest_sort(names->names, names->count) : nullptr;
    const uint32_t count = names->count;

    names->lost = names->lost || (count > 1 && !order);
    if (!order)
        return;
    drop_again(names->names, order, count);
    names->count = 0;
    for (uint32_t i = 0; i < count; i++)
        if (names->names[i])
            names->names[names->count++] = names->names[i];
    free(order);
}
