/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static bool is_loaded(uint32_t at)
{
    const stops_t *g = stops_get();
    const file_t *f = g->c->files;
    bool is = false;

    for (uint32_t i = 0; i < g->d->d.files; i++, f++)
        is = is || (f->loaded && f->of->len == g->lens[at]
            && !memcmp(f->of->bytes, g->bytes[at], g->lens[at]));
    return (is);
}

static uint32_t find_held(uint32_t name)
{
    uint32_t held = STOPS_NONE;

    for (uint32_t at = 0; at < STOPS_VARIANTS; at++)
        if (stops_variant(at)->name == name && is_loaded(at))
            held = at;
    return (held);
}

void stops_compare(void)
{
    uint32_t held = 0;
    uint32_t runs = 0;

    for (uint32_t name = 0; name < STOPS_NAMES; name++) {
        held = find_held(name);
        runs = stops_get_running(name);
        if (held == runs)
            continue;
        if (held == STOPS_NONE)
            stops_fail("Bridge has a module that the library does not hold");
        if (runs == STOPS_NONE)
            stops_fail("the library holds a module that Bridge has not");
        stops_fail("the library holds another module than the one of Bridge");
    }
}
