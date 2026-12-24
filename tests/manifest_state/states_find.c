/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "states.h"

bool states_parse(void *ud, const char *text,
    manifest_value_t *v)
{
    const states_t *g = ud;
    manifest_value_t raw = { .kind = MANIFEST_TEXT, .text = (char *)text };
    const uint32_t at = (uint32_t)strtoul(text + (text[0] == '#'), nullptr,
        10);

    states_copy(text[0] == '#' ? &g->entries[at].own : &raw, v);
    return (true);
}

int states_find([[maybe_unused]] void *ud, const char *const *names,
    uint32_t depth, manifest_found_t *found)
{
    char name[STATES_WORD] = "";
    const states_entry_t *e = nullptr;

    for (uint32_t i = 0; i < depth; i++) {
        strcat(name, i ? "." : "");
        strcat(name, names[i]);
    }
    e = states_find_entry(name);
    if (!e || e->host < 1)
        return (e ? e->host : 0);
    found->value = &e->stated;
    found->text = e->path[0] ? e->path : nullptr;
    return (1);
}
