/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#undef malloc
#include <stdlib.h>

#include "many.h"

void *many_malloc(size_t size)
{
    many_t *g = many_get();

    if (g->lost && size == g->lost && !(++g->given % 2))
        return (nullptr);
    return (__builtin_malloc(size));
}

const char *many_check_lost(const manifest_module_t *m)
{
    many_t *g = many_get();
    bridge_module_config_t cfg = {};
    bool taken = false;

    if (g->count < 16)
        return (nullptr);
    manifest_free(m->made);
    *m->made = (manifest_made_t){};
    g->given = 0;
    g->lost = sizeof(char *) * (g->count + g->twice + 2);
    taken = manifest_state(m, &cfg);
    g->lost = 0;
    g->reach[REACH_LOST]++;
    if (taken)
        return ("a manifest is taken when no memory is left for its order");
    return (g->given > 5 ? "each default keeps its own words" : nullptr);
}
