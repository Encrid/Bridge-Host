/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static bool is_cut(const char *name)
{
    return (!strcmp(stops_get()->cut, name));
}

static uintptr_t hash(const char *text)
{
    uintptr_t h = 1469598103934665603U;

    for (; *text; text++)
        h = (h ^ (unsigned char)*text) * 1099511628211U;
    return (h);
}

uintptr_t host_find_module(const host_t *h, const char *identity)
{
    const size_t len = strcspn(identity, "@") + !is_cut("prefix");
    bridge_module_info_t all[8] = {};
    const int count = bridge_list_modules(h->w, all, 8);

    for (int i = 0; i < count; i++)
        if (!strncmp(all[i].identity, identity, len))
            return (is_cut("text") ? hash(all[i].identity)
                : (uintptr_t)all[i].identity);
    return (0);
}

bool host_is_placed(const host_t *h, const char *identity, uintptr_t was)
{
    const uintptr_t is = host_find_module(h, identity);

    return (is && is != was && !is_cut("result"));
}
