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

uintptr_t host_find_module(const host_t *h, const char *identity)
{
    const size_t len = strcspn(identity, "@") + !is_cut("prefix");
    bridge_module_info_t all[8] = {};
    const int count = bridge_list_modules(h->w, all, 8);

    for (int i = 0; i < count; i++)
        if (!strncmp(all[i].identity, identity, len))
            return (is_cut("text") ? 1 : (uintptr_t)all[i].identity);
    return (0);
}

bool host_is_placed(const host_t *h, const char *identity, uintptr_t was)
{
    const uintptr_t is = host_find_module(h, identity);

    return (is && is != was && !is_cut("result"));
}
