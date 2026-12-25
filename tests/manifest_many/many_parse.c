/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "many.h"

bool many_parse(void *, const char *text, manifest_value_t *v)
{
    const many_t *g = many_get();
    char *name = nullptr;

    v->kind = MANIFEST_WHOLE;
    v->whole = strtoll(text, nullptr, 10);
    if (text[0] != '[')
        return (true);
    *v = (manifest_value_t){ .kind = MANIFEST_LIST,
        .items = calloc(g->reads + 1, sizeof(*v->items)) };
    for (uint32_t i = 0; v->items && i < g->reads; i++) {
        name = calloc(1, MANY_WORD);
        if (name)
            many_get_name(name, i / 2);
        v->items[v->count++] = (manifest_value_t){ .kind = MANIFEST_TEXT,
            .text = name };
    }
    return (v->items != nullptr);
}
